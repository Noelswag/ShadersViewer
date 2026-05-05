#include "myglwidgetspheres.h"
MyGLWidgetSpheres::MyGLWidgetSpheres(QWidget* parent):QOpenGLWidget(parent)

{

}

MyGLWidgetSpheres::~MyGLWidgetSpheres()

{

}

void MyGLWidgetSpheres::initializeGL()

{
    initializeOpenGLFunctions();
    glClearColor(0.5, 0.7, 1.0, 1.0);
    loadShaders();
    createBuffers2();

    lightPosition = glm::vec3(0.0, 0.0, 0.0);
    glUniform3fv(lightPosLoc, 1, &lightPosition[0]);
    glUniform1f(shininessLoc,1);
    lightColors = glm::vec3(1.0, 1.0, 1.0);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);


//    GLint vp[4];
//    glGetIntegerv(GL_VIEWPORT, vp);
    //half = vp[2]/2.0;
    //glUniform1f(halfLoc, half);
}

void MyGLWidgetSpheres::paintGL()

{
    glClear (GL_COLOR_BUFFER_BIT);      // Clears the frame-buffer
    glBindVertexArray(VAO1);                        //1. Enable the VAO
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);   //2. Renders the VAO
    glBindVertexArray(0);                                //3. Disable the VAO
}

void MyGLWidgetSpheres::changeToRed(int red)
{
    makeCurrent();
    //glClearColor(float(red)/100.0f, 0, 0, 1.0);
    update();
}

void MyGLWidgetSpheres::changeMode1()
{
    makeCurrent();
    glUniform1i(modeLoc, 1);
    update();
}

void MyGLWidgetSpheres::changeMode2()
{
    makeCurrent();
    glUniform1i(modeLoc, 2);
    update();
}

void MyGLWidgetSpheres::changeMode3()
{
    makeCurrent();
    glUniform1i(modeLoc, 3);
    update();
}

void MyGLWidgetSpheres::changeMode4()
{
    makeCurrent();
    glUniform1i(modeLoc, 4);
    update();
}

void MyGLWidgetSpheres::changeLightPos(int x)
{
    makeCurrent();
    float xPos = (float)x;
    lightPosition = glm::vec3(xPos, 0.0, 0.0);
    glUniform3fv(lightPosLoc, 1, &lightPosition[0]);
    //std::cout << "state:" << lightPosition.x << std::endl;
    update();

}

void MyGLWidgetSpheres::changeShininess(int x)
{
    makeCurrent();
    float xShine = (float)x;
    glUniform1f(shininessLoc, xShine);
    update();

}

void MyGLWidgetSpheres::changeLightR(int x)
{
    makeCurrent();
    float r = (float)x/255.0;
    lightColors = glm::vec3(r, lightColors.y, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetSpheres::changeLightG(int x)
{
    makeCurrent();
    float g = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, g, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetSpheres::changeLightB(int x)
{
    makeCurrent();
    float b = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, lightColors.y, b);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetSpheres::resizeGL(int width, int height)
{
    resolution=glm::vec2(width, height);
    glUniform2fv(resolutionLoc, 1, &resolution[0]);
//    halfW = width/2.0;
//    halfH = height/2.0;
//    glUniform1f(halfWLoc, halfW);
//    glUniform1f(halfHLoc, halfH);

}

void MyGLWidgetSpheres::createBuffers ()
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

void MyGLWidgetSpheres::createBuffers2()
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

void MyGLWidgetSpheres::loadShaders()
{
    program=new QOpenGLShaderProgram(this);
    if (!QFile::exists(":/fragment_sphere_Exam.frag")) {

    qCritical() << "ERROR: El fitxer :/fragment.frag no existeix als recursos!";
    return;
    }

    if (!QFile::exists(":/vertex.vert")) {

    qCritical() << "ERROR: El fitxer :/vertex.vert no existeix als recursos!";
    return;
    }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/vertex.vert")) {

                qCritical() << "Error en Vertex Shader:" << program->log();

            }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/fragment_sphere_Exam.frag")) {

    qCritical() << "Error en Fragment Shader:" << program->log();

        }

    if (!program->link()) {

            qCritical() << "Error enllaçant el programa:" << program->log();

        }

        program->bind();

        vertexLoc=glGetAttribLocation(program->programId(), "vertex");
        //colorLoc=glGetAttribLocation(program->programId(),"color");
        //scaleLoc=glGetUniformLocation(program->programId(),"scalefactor");
        //glUniform1f(scaleLoc, 0.3);
        resolutionLoc=glGetUniformLocation(program->programId(),"resolution");
        lightPosLoc=glGetUniformLocation(program->programId(),"lightPos");
        shininessLoc=glGetUniformLocation(program->programId(),"shininess");
        lightColorLoc=glGetUniformLocation(program->programId(),"lightColor");

//        halfWLoc=glGetUniformLocation(program->programId(),"halfW");
//        halfHLoc=glGetUniformLocation(program->programId(),"halfH");



//        modeLoc=glGetUniformLocation(program->programId(),"mode");
//        glUniform1i(modeLoc,1);
}

void MyGLWidgetSpheres::showState(int s)
{
    std::cout << "state:" << s << std::endl;
}


void MyGLWidgetSpheres::keyPressEvent(QKeyEvent *e)
{
    makeCurrent();
    switch(e->key())
    {
        case Qt::Key_A:
        halfW--;
        glUniform1f(halfWLoc, halfW);
        break;

        case Qt::Key_D:
        halfW++;
        glUniform1f(halfWLoc, halfW);
        break;

        case Qt::Key_W:
        halfH++;
        glUniform1f(halfHLoc, halfH);
        break;

        case Qt::Key_S:
        halfH--;
        glUniform1f(halfHLoc, halfH);
        break;


    }
    update();
}

void MyGLWidgetSpheres::mouseMoveEvent(QMouseEvent *e)
{
    makeCurrent();
    halfW = e->x();
    halfH = resolution.y - e->y();
    glUniform1f(halfWLoc, halfW);
    glUniform1f(halfHLoc, halfH);
    update();
}
