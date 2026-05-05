#include "modelresource.h"

ModelResource::ModelResource(std::string _path)
{
    path = _path;
}

void ModelResource::computeAABB()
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
            AABB[1].x = model.vertices()[i];
        }

        if(model.vertices()[i+1] < AABB[0].y)
        {
            AABB[0].y = model.vertices()[i+1];
        }
        if(model.vertices()[i+1] > AABB[1].y)
        {
            AABB[1].y = model.vertices()[i+1];
        }

        if(model.vertices()[i+2] < AABB[0].z)
        {
            AABB[0].z = model.vertices()[i+2];
        }
        if(model.vertices()[i+2] > AABB[1].z)
        {
            AABB[1].z = model.vertices()[i+2];
        }
    }
}

void ModelResource::loadShaders()
{
    std::cout << "entered loadshaders" << std::endl;
    std::cout << "created program" << std::endl;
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
    std::cout << "checked for shaders" << std::endl;

    if (!program.addShaderFromSourceFile(QOpenGLShader::Vertex, vertPath.c_str()))
    {

        qCritical() << "Error en Vertex Shader:" << program.log();

    }
    std::cout << "added vertex shader" << std::endl;

    if (!program.addShaderFromSourceFile(QOpenGLShader::Fragment, fragPath.c_str()))
    {
        qCritical() << "Error en Fragment Shader:" << program.log();
    }
    std::cout << "added fragment shader" << std::endl;

    if (!program.link())
    {

        qCritical() << "Error enllaçant el programa:" << program.log();

    }
    std::cout << "linked program" << std::endl;


    program.bind();
    std::cout << "bound program" << std::endl;

    vertexLoc = program.attributeLocation("vertex");
    std::cout << "added vertex attrib" << std::endl;

    colorLoc = program.attributeLocation("color");
    std::cout << "added color attrib" << std::endl;

    TGLoc = program.uniformLocation("TG");
    std::cout << "added TG Uniform" << std::endl;

    projLoc = program.uniformLocation("Proj");
    viewLoc = program.uniformLocation("View");

    std::cout << "added proj and view uniforms" << std::endl;

    program.release();
    std::cout << "released program" << std::endl;




}

void ModelResource::createBuffers()
{
    std::cout << "entered createBuffers" << std::endl;

    // Creation of the Vertex Array Object (VAO)
    glGenVertexArrays(1, &VAO1);   //1. Generate VAO
    std::cout << "Generated VAO" << std::endl;

    glBindVertexArray(VAO1);           //2. Bind VAO
    std::cout << "Bound VAO" << std::endl;

    // Creation of the VBO with vertices data
    GLuint VBO[2];
    glGenBuffers(2, VBO);             //3. Generate VBO
    std::cout << "Generated VBO" << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);   //4. Activate the VBO
    std::cout << "Activated VBO" << std::endl;
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_vertices(), GL_STATIC_DRAW); //5.Fill the VBO
    std::cout << "Filled VBO" << std::endl;

    // Activation of the attribute
    glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
    glEnableVertexAttribArray(vertexLoc);
    std::cout << "Activated Vertex Attribute" << std::endl;

    glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);   //4. Activate the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_matdiff(), GL_STATIC_DRAW); //5.Fill the VBO

    // Activation of the attribute
    glVertexAttribPointer(colorLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);   //6. Activate attribute    3=number of components of the vertices
    glEnableVertexAttribArray(colorLoc);
    std::cout << "Activated Color Attribute" << std::endl;


    glBindVertexArray(0);
}

void ModelResource::init(std::string _vertPath, std::string _fragPath)
{
    initializeOpenGLFunctions();
    std::cout << "initialized opengl functions for modelobj" << std::endl;
    model.load(path);
    computeAABB();
    vertPath = _vertPath;
    fragPath = _fragPath;
    std::cout << "added path" << std::endl;
    loadShaders();
    std::cout << "loaded shaders" << std::endl;
    createBuffers();
    std::cout << "created buffers" << std::endl;


}

void ModelResource::render(glm::mat4 TG)
{
    std::cout << "entering render" << std::endl;

    program.bind();
    std::cout << "bound program" << std::endl;

    glUniformMatrix4fv(TGLoc, 1, GL_FALSE, &TG[0][0]);
    std::cout << "declared tg" << std::endl;
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &proj[0][0]);
    std::cout << "declared proj" << std::endl;
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
    std::cout << "declared view" << std::endl;



    glBindVertexArray(VAO1);                        //1. Enable the VAO
    glDrawArrays(GL_TRIANGLES, 0, model.faces().size()*3);   //2. Renders the VAO
    glBindVertexArray(0);

    program.release();

}

void ModelResource::setProj(glm::mat4 _proj)
{
    proj=_proj;

}

void ModelResource::setView(glm::mat4 _view)
{
    view=_view;
}

glm::vec3 ModelResource::findCenter()
{
    computeAABB();
    glm::vec3 center;
    center.x = (AABB[0].x + AABB[1].x)/2;
    center.y = (AABB[0].y + AABB[1].y)/2;
    center.z = (AABB[0].z + AABB[1].z)/2;
    std::cout << "center: (" << center.x << ", " << center.y << ", " << center. z<< ")" << std::endl;
    return center;

}

glm::vec3 ModelResource::findBase()
{
    computeAABB();
    glm::vec3 base;
    base.x = (AABB[0].x + AABB[1].x)/2;
    base.y = AABB[0].y;
    base.z = (AABB[0].z + AABB[1].z)/2;
    return base;
}

float ModelResource::findRadius()
{
    return glm::distance(AABB[0], AABB[1])/2;
}
