#include "myglwidgetscene.h"
#include <QMessageBox>

MyGLWidgetScene::MyGLWidgetScene(QWidget* parent):QOpenGLWidget(parent)

{

}

MyGLWidgetScene::~MyGLWidgetScene()

{

}

void MyGLWidgetScene::initializeGL()

{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.5, 0.7, 1.0, 1.0);
    std::cout << "pre scene init" << std::endl;
    scene.init(true);
    std::cout << "post scene init" << std::endl;

    resolution = glm::vec2(width(), height());
    loadLightingShaders();
    initGBuffer();
//    loadShaders();
//    model.load("models/HomerProves.obj");
//    createBuffers3();

    //lightPosition = glm::vec3(0.0, 0.0, 0.0);
    //glUniform3fv(lightPosLoc, 1, &lightPosition[0]);
    //glUniform1f(shininessLoc,1);
    //lightColors = glm::vec3(1.0, 1.0, 1.0);
    //glUniform3fv(lightColorLoc, 1, &lightColors[0]);


//    GLint vp[4];
//    glGetIntegerv(GL_VIEWPORT, vp);
    //half = vp[2]/2.0;
    //glUniform1f(halfLoc, half);
}

void MyGLWidgetScene::modelTransform()
{
    glm::mat4 TG(1.0);
    //TG = glm::scale(TG, glm::vec3(0.1, 0.1, 0.1));
    //TG = glm::translate(TG, glm::vec3(0.0, 0.0, 0.0));
    TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    glUniformMatrix4fv(TGLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidgetScene::paintGL()

{
    // 1. Geometry Pass
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // Clear G-Buffer to black (so normals are 0 and we can discard)
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    std::cout << "pre render" << std::endl;
    scene.render();
    std::cout << "post render" << std::endl;

    // 2. Lighting Pass
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f); // Clear default FB to the sky blue color
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (lightingPassProgram) {
        lightingPassProgram->bind();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gPosition);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, gNormal);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, gAlbedoSpec);

        glm::vec4 lightPosView = scene.camera.getViewMatrix() * glm::vec4(scene.lightPosition, 1.0f);
        lightingPassProgram->setUniformValue("lightPos", lightPosView.x, lightPosView.y, lightPosView.z);

        glm::vec4 lightDirWorld = glm::vec4(0.0f, -1.0f, 0.0f, 0.0f);
        glm::vec4 lightDirView = scene.camera.getViewMatrix() * lightDirWorld;
        lightingPassProgram->setUniformValue("lightDir", lightDirView.x, lightDirView.y, lightDirView.z);

        lightingPassProgram->setUniformValue("mode", currentMode);
        lightingPassProgram->setUniformValue("extinction", fogDensity);
        lightingPassProgram->setUniformValue("scatteringFactor", beamBrightness);
        lightingPassProgram->setUniformValue("spotlightBrightness", spotlightBrightness);
        lightingPassProgram->setUniformValue("ambientBrightness", ambientBrightness);

        float outerCutoffVal = cos(glm::radians(spotlightAngle));
        float innerAngle = spotlightAngle - 5.0f;
        if (innerAngle < 0.0f) innerAngle = 0.0f;
        float cutoffVal = cos(glm::radians(innerAngle));
        lightingPassProgram->setUniformValue("cutoff", cutoffVal);
        lightingPassProgram->setUniformValue("outerCutoff", outerCutoffVal);

        glDisable(GL_DEPTH_TEST);
        renderQuad();
        glEnable(GL_DEPTH_TEST);
        
        lightingPassProgram->release();
    }


    // Clears the frame-buffer
//    glBindVertexArray(VAO1);                        //1. Enable the VAO
//    modelTransform();
//    glDrawArrays(GL_TRIANGLES, 0, model.faces().size()*3);   //2. Renders the VAO
//    glBindVertexArray(0);
}

void MyGLWidgetScene::changeToRed(int red)
{
    makeCurrent();
    glClearColor(float(red)/100.0f, 0, 0, 1.0);
    update();
}

void MyGLWidgetScene::changeMode1()
{
    makeCurrent();
    currentMode = 1;
    update();
}

void MyGLWidgetScene::changeMode2()
{
    makeCurrent();
    currentMode = 2;
    update();
}

void MyGLWidgetScene::changeMode3()
{
    makeCurrent();
    currentMode = 3;
    update();
}

void MyGLWidgetScene::changeMode4()
{
    makeCurrent();
    currentMode = 4;
    update();
}

void MyGLWidgetScene::changeLightPos(int x)
{
    makeCurrent();
    float xPos = (float)x;
    lightPosition = glm::vec3(xPos, 0.0, 0.0);
    glUniform3fv(lightPosLoc, 1, &lightPosition[0]);
    //std::cout << "state:" << lightPosition.x << std::endl;
    update();

}

void MyGLWidgetScene::changeShininess(int x)
{
    makeCurrent();
    float xShine = (float)x;
    glUniform1f(shininessLoc, xShine);
    update();

}

void MyGLWidgetScene::changeLightR(int x)
{
    makeCurrent();
    float r = (float)x/255.0;
    lightColors = glm::vec3(r, lightColors.y, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetScene::changeLightG(int x)
{
    makeCurrent();
    float g = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, g, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetScene::changeLightB(int x)
{
    makeCurrent();
    float b = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, lightColors.y, b);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetScene::resizeGL(int width, int height)
{
    resolution=glm::vec2(width, height);
    glUniform2fv(resolutionLoc, 1, &resolution[0]);
    float ra = (float)width/(float)height;
    scene.setCameraAspectRatio(ra);
//    halfW = width/2.0;
//    halfH = height/2.0;
//    glUniform1f(halfWLoc, halfW);
//    glUniform1f(halfHLoc, halfH);
    initGBuffer();

}

void MyGLWidgetScene::createBuffers ()
{
    glm::vec3 VertCol[6];
    VertCol[0] = glm::vec3(-1.0, -1.0, 0.0);
    VertCol[1] = glm::vec3(1.0, 0.0, 0.0);
    VertCol[2] = glm::vec3(1.0, -1.0, 0.0);
    VertCol[3] = glm::vec3(0.0, 1.0, 0.0);
    VertCol[4] = glm::vec3(0.0, 1.0, 0.0);
    VertCol[5] = glm::vec3(0.0, 0.0, 1.0);

    /*glm::vec3 Vertices[3];  // Defines a triangle with default camera
    Vertices[0] = glm::vec3(-1.0, -1.0, 0.0);
    Vertices[1] = glm::vec3(1.0, -1.0, 0.0);
    Vertices[2] = glm::vec3(0.0, 1.0, 0.0);*/

   // Creation of the Vertex Array Object (VAO)
   glGenVertexArrays(1, &VAO1);   //1. Generate VAO
   glBindVertexArray(VAO1);           //2. Bind VAO
   // Creation of the VBO with vertices data
   GLuint VBO1;
   glGenBuffers(1, &VBO1);             //3. Generate VBO
   glBindBuffer(GL_ARRAY_BUFFER, VBO1);   //4. Activate the VBO
   glBufferData(GL_ARRAY_BUFFER, sizeof(VertCol), VertCol, GL_STATIC_DRAW); //5.Fill the VBO

   GLsizei stride = 2* sizeof (glm::vec3);

   // Activation of the attribute
   glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, stride, 0);   //6. Activate attribute    3=number of components of the vertices
   glEnableVertexAttribArray(vertexLoc);
   glVertexAttribPointer(colorLoc, 3, GL_FLOAT, GL_FALSE, stride, (void*)sizeof(glm::vec3));   //6. Activate attribute    3=number of components of the vertices
   glEnableVertexAttribArray(colorLoc);


//   glm::vec3 Colors[3];  // Defines a triangle with default camera
//   Colors[0] = glm::vec3(1.0, 0.0, 0.0);
//   Colors[1] = glm::vec3(0.0, 0.0, 1.0);
//   Colors[2] = glm::vec3(0.0, 1.0, 0.0);
//   GLuint VBO2;
//   glGenBuffers(1, &VBO2);             //3. Generate VBO
//   glBindBuffer(GL_ARRAY_BUFFER, VBO2);   //4. Activate the VBO
//   glBufferData(GL_ARRAY_BUFFER, sizeof(Colors), Colors, GL_STATIC_DRAW); //5.Fill the VBO

//   // Activation of the attribute
//   glVertexAttribPointer(colorLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
//   glEnableVertexAttribArray(colorLoc);

   // Disable the VAO
   glBindVertexArray(0);
}

void MyGLWidgetScene::createBuffers2()
{
    glm::vec3 Verts[4];
    Verts[0] = glm::vec3(-1.0, 1.0, -1.0);
    Verts[1] = glm::vec3(-1.0, -1.0, -1.0);
    Verts[2] = glm::vec3(1.0, 1.0, -1.0);
    Verts[3] = glm::vec3(1.0, -1.0, -1.0);

    glGenVertexArrays(1, &VAO1);   //1. Generate VAO
    glBindVertexArray(VAO1);           //2. Bind VAO
    GLuint VBO1;
    glGenBuffers(1, &VBO1);             //3. Generate VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);   //4. Activate the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(Verts), Verts, GL_STATIC_DRAW); //5.Fill the VBO
    glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
    glEnableVertexAttribArray(vertexLoc);

}

void MyGLWidgetScene::createBuffers3()
{
    // Creation of the Vertex Array Object (VAO)
    glGenVertexArrays(1, &VAO1);   //1. Generate VAO
    glBindVertexArray(VAO1);           //2. Bind VAO
    // Creation of the VBO with vertices data
    GLuint VBO[2];
    glGenBuffers(2, VBO);             //3. Generate VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);   //4. Activate the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_vertices(), GL_STATIC_DRAW); //5.Fill the VBO

    // Activation of the attribute
    glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
    glEnableVertexAttribArray(vertexLoc);

    glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);   //4. Activate the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_matdiff(), GL_STATIC_DRAW); //5.Fill the VBO

    // Activation of the attribute
    glVertexAttribPointer(colorLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
    glEnableVertexAttribArray(colorLoc);

    glBindVertexArray(0);
}

void MyGLWidgetScene::loadShaders()
{
    program=new QOpenGLShaderProgram(this);
    if (!QFile::exists(":/model.frag")) {

    qCritical() << "ERROR: El fitxer :/fragment.frag no existeix als recursos!";
    return;
    }

    if (!QFile::exists(":/model.vert")) {

    qCritical() << "ERROR: El fitxer :/vertex.vert no existeix als recursos!";
    return;
    }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/model.vert")) {

                qCritical() << "Error en Vertex Shader:" << program->log();

            }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/model.frag")) {

    qCritical() << "Error en Fragment Shader:" << program->log();

        }

    if (!program->link()) {

            qCritical() << "Error enllaçant el programa:" << program->log();

        }

        program->bind();

        vertexLoc=glGetAttribLocation(program->programId(), "vertex");
        colorLoc=glGetAttribLocation(program->programId(),"color");
        TGLoc=glGetUniformLocation(program->programId(), "TG");
        //scaleLoc=glGetUniformLocation(program->programId(),"scalefactor");
        //glUniform1f(scaleLoc, 0.3);
        //resolutionLoc=glGetUniformLocation(program->programId(),"resolution");
        //lightPosLoc=glGetUniformLocation(program->programId(),"lightPos");
        //shininessLoc=glGetUniformLocation(program->programId(),"shininess");
        //lightColorLoc=glGetUniformLocation(program->programId(),"lightColor");

//        halfWLoc=glGetUniformLocation(program->programId(),"halfW");
//        halfHLoc=glGetUniformLocation(program->programId(),"halfH");



//        modeLoc=glGetUniformLocation(program->programId(),"mode");
//        glUniform1i(modeLoc,1);
}

void MyGLWidgetScene::showState(int s)
{
    std::cout << "state:" << s << std::endl;
}


void MyGLWidgetScene::keyPressEvent(QKeyEvent *e)
{
    makeCurrent();
    switch(e->key())
    {
        case Qt::Key_A:
        scene.orbitCamera(-45);
        //changeMode1();
        break;

        case Qt::Key_D:
        scene.orbitCamera(45);
        //changeMode2();
        break;

        case Qt::Key_W:
        scene.moveCameraForward(0.1);
        //changeMode3();
        break;

        case Qt::Key_S:
        scene.moveCameraForward(-0.1);
        //changeMode4();
        break;


    }
    update();
}

void MyGLWidgetScene::mouseMoveEvent(QMouseEvent *e)
{
    makeCurrent();
    halfW = e->x();
    halfH = resolution.y - e->y();
    glUniform1f(halfWLoc, halfW);
    glUniform1f(halfHLoc, halfH);
    update();
}

void MyGLWidgetScene::initGBuffer()
{
    if (gBuffer != 0) {
        glDeleteFramebuffers(1, &gBuffer);
        glDeleteTextures(1, &gPosition);
        glDeleteTextures(1, &gNormal);
        glDeleteTextures(1, &gAlbedoSpec);
        glDeleteRenderbuffers(1, &rboDepth);
    }
    int SCR_WIDTH = resolution.x > 0 ? resolution.x : 800;
    int SCR_HEIGHT = resolution.y > 0 ? resolution.y : 600;

    glGenFramebuffers(1, &gBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);

    // position color buffer
    glGenTextures(1, &gPosition);
    glBindTexture(GL_TEXTURE_2D, gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gPosition, 0);

    // normal color buffer
    glGenTextures(1, &gNormal);
    glBindTexture(GL_TEXTURE_2D, gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, gNormal, 0);

    // color + specular color buffer
    glGenTextures(1, &gAlbedoSpec);
    glBindTexture(GL_TEXTURE_2D, gAlbedoSpec);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, gAlbedoSpec, 0);

    // tell OpenGL which color attachments we'll use (of this framebuffer) for rendering 
    GLuint attachments[3] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 };
    glDrawBuffers(3, attachments);

    // create and attach depth buffer (renderbuffer)
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, SCR_WIDTH, SCR_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "Framebuffer not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void MyGLWidgetScene::loadLightingShaders()
{
    lightingPassProgram = new QOpenGLShaderProgram(this);
    if (!lightingPassProgram->addShaderFromSourceFile(QOpenGLShader::Vertex, "deferred_light.vert")) {
        qCritical() << "Error en Vertex Shader:" << lightingPassProgram->log();
        QMessageBox::critical(this, "Shader Error", "Failed to load deferred_light.vert!\n" + lightingPassProgram->log());
    }
    if (!lightingPassProgram->addShaderFromSourceFile(QOpenGLShader::Fragment, "deferred_light.frag")) {
        qCritical() << "Error en Fragment Shader:" << lightingPassProgram->log();
        QMessageBox::critical(this, "Shader Error", "Failed to load deferred_light.frag!\n" + lightingPassProgram->log());
    }
    if (!lightingPassProgram->link()) {
        qCritical() << "Error enllaçant el programa:" << lightingPassProgram->log();
        QMessageBox::critical(this, "Shader Error", "Failed to link deferred lighting program!\n" + lightingPassProgram->log());
    }
    
    lightingPassProgram->bind();
    lightingPassProgram->setUniformValue("gPosition", 0);
    lightingPassProgram->setUniformValue("gNormal", 1);
    lightingPassProgram->setUniformValue("gAlbedoSpec", 2);
    lightingPassProgram->release();
}

void MyGLWidgetScene::renderQuad()
{
    if (quadVAO == 0)
    {
        float quadVertices[] = {
            // positions        // texture Coords
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void MyGLWidgetScene::changeFogDensity(int x)
{
    makeCurrent();
    fogDensity = (float)x / 500.0f; // Slider [0..100] -> [0.0..0.2]
    update();
}

void MyGLWidgetScene::changeBeamBrightness(int x)
{
    makeCurrent();
    beamBrightness = (float)x / 100.0f; // Slider [0..100] -> [0.0..1.0]
    update();
}

void MyGLWidgetScene::changeSpotlightBrightness(int x)
{
    makeCurrent();
    spotlightBrightness = (float)x / 33.33f; // Slider [0..100] -> [0.0..3.0]
    update();
}

void MyGLWidgetScene::changeAmbientBrightness(int x)
{
    makeCurrent();
    ambientBrightness = (float)x / 100.0f; // Slider [0..100] -> [0.0..1.0]
    update();
}

void MyGLWidgetScene::changeSpotlightAngle(int x)
{
    makeCurrent();
    spotlightAngle = (float)x; // Slider value represents degrees directly!
    update();
}
