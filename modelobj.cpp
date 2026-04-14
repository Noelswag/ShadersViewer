#include "modelobj.h"

ModelOBJ::ModelOBJ(std::string path)
{
    model.load(path);
    computeAABB();
}

void ModelOBJ::computeAABB()
{
    //start by finding max x
    AABB[0].x = model.vertices()[0];
    AABB[0].y = model.vertices()[1];
    AABB[0].z = model.vertices()[2];

    AABB[1].x = model.vertices()[0];
    AABB[1].y = model.vertices()[1];
    AABB[1].z = model.vertices()[2];
    int vertexCount = model.vertices().size();
    for (int i = 0; i < vertexCount; i +=3)
    {
        if(model.vertices()[i] < AABB[0].x)
        {
            AABB[0].x = model.vertices()[i];
        }
        if(model.vertices()[i] > AABB[1].x)
        {
            AABB[0].x = model.vertices()[i];
        }

        if(model.vertices()[i+1] < AABB[0].y)
        {
            AABB[0].y = model.vertices()[i+1];
        }
        if(model.vertices()[i+1] > AABB[1].y)
        {
            AABB[0].y = model.vertices()[i+1];
        }

        if(model.vertices()[i+2] < AABB[0].z)
        {
            AABB[0].z = model.vertices()[i+2];
        }
        if(model.vertices()[i+2] > AABB[1].z)
        {
            AABB[0].z = model.vertices()[i+2];
        }
    }
}

void ModelOBJ::loadShaders()
{
    program = new QOpenGLShaderProgram();
    if (!QFile::exists(fragPath.c_str()))
    {
        std::string errorMessage = "ERROR: El fitxer " + fragPath + " no existeix als recursos!";

        qCritical() << errorMessage.c_str();
        return;
    }

    if (!QFile::exists(vertPath.c_str()))
    {
        std::string errorMessage = "ERROR: El fitxer " + vertPath + " no existeix als recursos!";

        qCritical() << errorMessage.c_str();
        return;
    }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertPath.c_str()))
    {

        qCritical() << "Error en Vertex Shader:" << program->log();

    }

    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragPath.c_str()))
    {
        qCritical() << "Error en Fragment Shader:" << program->log();
    }

    if (!program->link())
    {

        qCritical() << "Error enllaçant el programa:" << program->log();

    }

    program->bind();

    vertexLoc=glGetAttribLocation(program->programId(), "vertex");
    colorLoc=glGetAttribLocation(program->programId(),"color");
    TGLoc=glGetUniformLocation(program->programId(), "TG");



}

void ModelOBJ::createBuffers()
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

void ModelOBJ::init(std::string _vertPath, std::string _fragPath)
{
    vertPath = _vertPath;
    fragPath = _fragPath;
}

void ModelOBJ::render()
{
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);      // Clears the frame-buffer
    glBindVertexArray(VAO1);                        //1. Enable the VAO
    glDrawArrays(GL_TRIANGLES, 0, model.faces().size()*3);   //2. Renders the VAO
    glBindVertexArray(0);
}

void ModelOBJ::setTG(glm::mat4 TG)
{
    glUniformMatrix4fv(TGLoc, 1, GL_FALSE, &TG[0][0]);
}
