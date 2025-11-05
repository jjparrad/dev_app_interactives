#include "systemwindow.h"
#include <QMatrix4x4>
#include <QOpenGLShader>
#include <QScreen>
#include <QtMath>
#include <QDebug>
#include <QMouseEvent>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_4_3_Core>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

void ParticleSystemWindow::initialize() {
    m_context = new QOpenGLContext(this);
    m_context->create();

    //Switch to OpenGL context
    m_context->makeCurrent(this);
    gl43 = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_4_3_Core>();
    if (!gl43) {
        qFatal("Impossible to initialize OpenGLFunction 4.3 Core.");
    }
    gl43->initializeOpenGLFunctions();
    srand(static_cast<unsigned int>(QDateTime::currentMSecsSinceEpoch() & 0xFFFFFFFF));

    particles.resize(numParticles);
    for (auto& p : particles) p.init();

    vbo.create();
    /*vbo.bind();
    vbo.allocate(numParticles * 3 * sizeof(GLfloat));
*/
    m_camera.setAspectRatio(width() / float(height()));

    program = new QOpenGLShaderProgram(this);
    program->addShaderFromSourceFile(QOpenGLShader::Vertex, "../shaders/particle.vert");
    program->addShaderFromSourceFile(QOpenGLShader::Geometry, "../shaders/particle.geom");
    program->addShaderFromSourceFile(QOpenGLShader::Fragment, "../shaders/particle.frag");
    program->link();
    program->bind();


    matrixUniform = program->uniformLocation("mvp");
    textureUniform = program->uniformLocation("particleTexture");
    

    glEnable(GL_PROGRAM_POINT_SIZE);
    glPointSize(5.0f);


    if (particleTextureID != 0) {
        glDeleteTextures(1, &particleTextureID);
    }


    int width, height, nrChannels;
    unsigned char* data = stbi_load("../data/smoke.png", &width, &height, &nrChannels, 0);
    if (!data) {
        std::cerr << "Failed to load texture: data/smoke.png" << std::endl;
    } else {
        glGenTextures(1, &particleTextureID);
        glBindTexture(GL_TEXTURE_2D, particleTextureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        GLenum format = GL_RGB;
        if (nrChannels == 1) format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
    }
    stbi_image_free(data);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, particleTextureID);
    program->setUniformValue(textureUniform, 0);


    // GLuint ssbo;
    // glGenBuffers(1, &ssbo);
    // glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    // glBufferData(GL_SHADER_STORAGE_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_DYNAMIC_COPY);
    // glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, ssbo);
    // glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
    
    t.start();
    lastTime = t.elapsed();
}

void ParticleSystemWindow::render() {
    const qreal retinaScale = devicePixelRatio();
    glViewport(0, 0, width() * retinaScale, height() * retinaScale);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(1.f, 1.0f, 1.0f, 1.0f);

    particlePositions.clear();
    particlePositions.reserve(numParticles * 3);

    int deltaTime = t.elapsed() - lastTime;
    lastTime = t.elapsed();
    for (auto& p : particles) {
        p.animate(deltaTime);
        particlePositions.push_back(p.pos.x());
        particlePositions.push_back(p.pos.y());
        particlePositions.push_back(p.pos.z());
    }
    vbo.bind();
    vbo.allocate(particlePositions.data(), particlePositions.size() * sizeof(GLfloat) * 3);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    program->bind();
    
    QMatrix4x4 mvp = m_camera.projectionMatrix() * m_camera.viewMatrix();
    program->setUniformValue(matrixUniform, mvp);

    glDrawArrays(GL_POINTS, 0, numParticles);

    program->release();
}


