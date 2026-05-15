#include "myglwidgetmodel.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QFileInfo>
MyGLWidgetModel::MyGLWidgetModel(QWidget* parent):QOpenGLWidget(parent)

{

}

MyGLWidgetModel::~MyGLWidgetModel()

{

}

void MyGLWidgetModel::initializeGL()

{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.5, 0.7, 1.0, 1.0);
    std::cout << "pre scene init" << std::endl;
    scene.init(false);
    std::cout << "post scene init" << std::endl;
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

void MyGLWidgetModel::modelTransform()
{
    glm::mat4 TG(1.0);
    //TG = glm::scale(TG, glm::vec3(0.1, 0.1, 0.1));
    //TG = glm::translate(TG, glm::vec3(0.0, 0.0, 0.0));
    TG = glm::rotate(TG, -(float)M_PI, glm::vec3(0.0,1.0,0.0));
    glUniformMatrix4fv(TGLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidgetModel::paintGL()

{
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    std::cout << "pre render" << std::endl;
    scene.render();
    std::cout << "post render" << std::endl;


    // Clears the frame-buffer
//    glBindVertexArray(VAO1);                        //1. Enable the VAO
//    modelTransform();
//    glDrawArrays(GL_TRIANGLES, 0, model.faces().size()*3);   //2. Renders the VAO
//    glBindVertexArray(0);
}

void MyGLWidgetModel::changeToRed(int red)
{
    makeCurrent();
    glClearColor(float(red)/100.0f, 0, 0, 1.0);
    update();
}

void MyGLWidgetModel::changeMode1()
{
    makeCurrent();
    glUniform1i(modeLoc, 1);
    update();
}

void MyGLWidgetModel::changeMode2()
{
    makeCurrent();
    glUniform1i(modeLoc, 2);
    update();
}

void MyGLWidgetModel::changeMode3()
{
    makeCurrent();
    glUniform1i(modeLoc, 3);
    update();
}

void MyGLWidgetModel::changeMode4()
{
    makeCurrent();
    glUniform1i(modeLoc, 4);
    update();
}

void MyGLWidgetModel::changeLightPos(int x)
{
    makeCurrent();
    float xPos = (float)x;
    lightPosition = glm::vec3(xPos, 0.0, 0.0);
    glUniform3fv(lightPosLoc, 1, &lightPosition[0]);
    //std::cout << "state:" << lightPosition.x << std::endl;
    update();

}

void MyGLWidgetModel::changeShininess(int x)
{
    makeCurrent();
    float xShine = (float)x;
    glUniform1f(shininessLoc, xShine);
    update();

}

void MyGLWidgetModel::changeLightR(int x)
{
    makeCurrent();
    float r = (float)x/255.0;
    lightColors = glm::vec3(r, lightColors.y, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetModel::changeLightG(int x)
{
    makeCurrent();
    float g = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, g, lightColors.z);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetModel::changeLightB(int x)
{
    makeCurrent();
    float b = (float)x/255.0;
    lightColors = glm::vec3(lightColors.x, lightColors.y, b);
    glUniform3fv(lightColorLoc, 1, &lightColors[0]);
    update();
}

void MyGLWidgetModel::resizeGL(int width, int height)
{
    resolution=glm::vec2(width, height);
    glUniform2fv(resolutionLoc, 1, &resolution[0]);
    float ra = (float)width/(float)height;
    scene.setCameraAspectRatio(ra);
//    halfW = width/2.0;
//    halfH = height/2.0;
//    glUniform1f(halfWLoc, halfW);
//    glUniform1f(halfHLoc, halfH);

}

void MyGLWidgetModel::createBuffers ()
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

void MyGLWidgetModel::createBuffers2()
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

void MyGLWidgetModel::createBuffers3()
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

void MyGLWidgetModel::loadShaders()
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

void MyGLWidgetModel::showState(int s)
{
    std::cout << "state:" << s << std::endl;
}


void MyGLWidgetModel::keyPressEvent(QKeyEvent *e)
{
    makeCurrent();
    switch(e->key())
    {
        case Qt::Key_A:
        halfW--;
        scene.orbitCamera(-45);
        break;

        case Qt::Key_D:
        scene.orbitCamera(45);
        break;

        case Qt::Key_W:
        scene.moveCameraForward(0.1);
        break;

        case Qt::Key_S:
        scene.moveCameraForward(-0.1);
        break;


    }
    update();
}

void MyGLWidgetModel::mouseMoveEvent(QMouseEvent *e)
{
    makeCurrent();
    halfW = e->x();
    halfH = resolution.y - e->y();
    glUniform1f(halfWLoc, halfW);
    glUniform1f(halfHLoc, halfH);
    update();
}

void MyGLWidgetModel::toggleTexture(bool check)
{
    makeCurrent();
    scene.toggleTexture(check);
    update();
}

void MyGLWidgetModel::toggleNormalMap(bool check)
{
    makeCurrent();
    scene.toggleNormalMap(check);
    update();
}

void MyGLWidgetModel::changeLightOffset(int o)
{
    makeCurrent();
    scene.setOffset(o);
    update();
}

void MyGLWidgetModel::loadModelFromFile()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open 3D Model"),
        QString(),
        tr("OBJ Models (*.obj)"));

    // Dialog was cancelled
    if (filePath.isEmpty())
        return;

    // Guard: reject anything that isn't a .obj file
    if (QFileInfo(filePath).suffix().toLower() != "obj")
    {
        QMessageBox::warning(
            this,
            tr("Unsupported Format"),
            tr("Only .obj files are supported.\nPlease select a valid .obj file."));
        return;
    }

    makeCurrent();
    scene.initAsModelViewer(filePath.toStdString());
    update();
}
