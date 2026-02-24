#include "myglwidget.h"
MyGLWidget::MyGLWidget(QWidget* parent):QOpenGLWidget(parent)

{

}

MyGLWidget::~MyGLWidget()

{

}

void MyGLWidget::initializeGL()

{
    initializeOpenGLFunctions();
    glClearColor(0.5, 0.7, 1.0, 1.0);
    loadShaders();
    createBuffers();
}

void MyGLWidget::paintGL()

{
    glClear (GL_COLOR_BUFFER_BIT);      // Clears the frame-buffer
    glBindVertexArray(VAO1);                        //1. Enable the VAO
    glDrawArrays(GL_TRIANGLES, 0, 3);   //2. Renders the VAO
    glBindVertexArray(0);                                //3. Disable the VAO
}

void MyGLWidget::changeToRed(int red)
{
    makeCurrent();
    glClearColor(float(red)/100.0f, 0, 0, 1.0);
    update();
}
void MyGLWidget::resizeGL(int width, int height)

{

}

void MyGLWidget::createBuffers ()
{
    glm::vec3 Vertices[3];  // Defines a triangle with default camera
    Vertices[0] = glm::vec3(-1.0, -1.0, 0.0);
    Vertices[1] = glm::vec3(1.0, -1.0, 0.0);
    Vertices[2] = glm::vec3(0.0, 1.0, 0.0);

// Creation of the Vertex Array Object (VAO)
   glGenVertexArrays(1, &VAO1);   //1. Generate VAO
   glBindVertexArray(VAO1);           //2. Bind VAO
   // Creation of the VBO with vertices data
   GLuint VBO1;
   glGenBuffers(1, &VBO1);             //3. Generate VBO
   glBindBuffer(GL_ARRAY_BUFFER, VBO1);   //4. Activate the VBO
   glBufferData(GL_ARRAY_BUFFER, sizeof(Vertices), Vertices, GL_STATIC_DRAW); //5.Fill the VBO

   // Activation of the attribute
   glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
   glEnableVertexAttribArray(vertexLoc);
   // Disable the VAO
   glBindVertexArray(0);
}

void MyGLWidget::loadShaders()
{
    program=new QOpenGLShaderProgram(this);
    if (!QFile::exists(":/fragment.frag")) {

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

    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/fragment.frag")) {

    qCritical() << "Error en Fragment Shader:" << program->log();

        }

    if (!program->link()) {

            qCritical() << "Error enllaçant el programa:" << program->log();

        }

        program->bind();

        vertexLoc=glGetAttribLocation(program->programId(), "vertex");
}
