#include "modelresource.h"
#include <QMessageBox>
#include <iostream>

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
        QMessageBox::critical(nullptr, "Shader Error", QString::fromStdString(errorMessage));
        qCritical() << errorMessage.c_str();
        return;
    }

    if (!QFile::exists(vertPath.c_str()))
    {
        std::string errorMessage = "ERROR: El fitxer " + vertPath + " no existeix als recursos!";
        QMessageBox::critical(nullptr, "Shader Error", QString::fromStdString(errorMessage));
        qCritical() << errorMessage.c_str();
        return;
    }
    std::cout << "checked for shaders" << std::endl;

    if (!program.addShaderFromSourceFile(QOpenGLShader::Vertex, vertPath.c_str()))
    {
        qCritical() << "Error en Vertex Shader:" << program.log();
        QMessageBox::critical(nullptr, "Shader Error", "Failed to compile " + QString::fromStdString(vertPath) + ":\n" + program.log());
    }
    std::cout << "added vertex shader" << std::endl;

    if (!program.addShaderFromSourceFile(QOpenGLShader::Fragment, fragPath.c_str()))
    {
        qCritical() << "Error en Fragment Shader:" << program.log();
        QMessageBox::critical(nullptr, "Shader Error", "Failed to compile " + QString::fromStdString(fragPath) + ":\n" + program.log());
    }
    std::cout << "added fragment shader" << std::endl;

    if (!program.link())
    {
        qCritical() << "Error enllaçant el programa:" << program.log();
        QMessageBox::critical(nullptr, "Shader Error", "Failed to link model shader program!\n" + program.log());
    }
    std::cout << "linked program" << std::endl;


    program.bind();
    std::cout << "bound program" << std::endl;

    vertexLoc = program.attributeLocation("vertex");
    std::cout << "added vertex attrib" << std::endl;

    colorLoc = program.attributeLocation("color");
    std::cout << "added color attrib" << std::endl;

    normalLoc = program.attributeLocation("normal");
    std::cout << "added normal attrib" << std::endl;

    tangentLoc = program.attributeLocation("tangent");
    std::cout << "added tangent attrib" << std::endl;

    bitangentLoc = program.attributeLocation("bitangent");
    std::cout << "added bitangent attrib" << std::endl;

    matambLoc = program.attributeLocation("matamb");
    std::cout << "added matamb attrib" << std::endl;

    matspecLoc = program.attributeLocation("matspec");
    std::cout << "added matspec attrib" << std::endl;

    matshinLoc = program.attributeLocation("matshin");
    std::cout << "added matshin attrib" << std::endl;

    texCoordLoc = program.attributeLocation("texCoord");
    std::cout << "added texCoord attrib" << std::endl;

    TGLoc = program.uniformLocation("TG");
    std::cout << "added TG Uniform" << std::endl;

    projLoc        = program.uniformLocation("Proj");
    viewLoc        = program.uniformLocation("View");
    hasTextureLoc  = program.uniformLocation("hasTexture");
    texMapLoc      = program.uniformLocation("texMap");
    hasBumpMapLoc  = program.uniformLocation("hasBumpMap");
    bumpMapLoc     = program.uniformLocation("bumpMap");
    lightPosLoc    = program.uniformLocation("lightPos");

    std::cout << "added proj, view, texture and bump uniforms" << std::endl;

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

    // Creation of the VBOs (vertices, color, texcoords, normals, matamb, matspec, matshin, tangents, bitangents)
    GLuint VBO[9];
    glGenBuffers(9, VBO);             //3. Generate VBOs
    std::cout << "Generated VBOs" << std::endl;

    // VBO[0]: vertex positions
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_vertices(), GL_STATIC_DRAW);
    glVertexAttribPointer(vertexLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(vertexLoc);
    std::cout << "Activated Vertex Attribute" << std::endl;

    // VBO[1]: diffuse color (used as 'color' in shader)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_matdiff(), GL_STATIC_DRAW);
    glVertexAttribPointer(colorLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(colorLoc);
    std::cout << "Activated Color Attribute" << std::endl;

    // VBO[2]: texture coordinates (vec2 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 2, model.VBO_texCoords(), GL_STATIC_DRAW);
    glVertexAttribPointer(texCoordLoc, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(texCoordLoc);
    std::cout << "Activated TexCoord Attribute" << std::endl;

    // VBO[3]: normals (vec3 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[3]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_normals(), GL_STATIC_DRAW);
    glVertexAttribPointer(normalLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(normalLoc);
    std::cout << "Activated Normal Attribute" << std::endl;

    // VBO[4]: ambient material (vec3 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[4]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_matamb(), GL_STATIC_DRAW);
    glVertexAttribPointer(matambLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(matambLoc);
    std::cout << "Activated Matamb Attribute" << std::endl;

    // VBO[5]: specular material (vec3 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[5]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_matspec(), GL_STATIC_DRAW);
    glVertexAttribPointer(matspecLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(matspecLoc);
    std::cout << "Activated Matspec Attribute" << std::endl;

    // VBO[6]: shininess (1 float per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[6]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 1, model.VBO_matshin(), GL_STATIC_DRAW);
    glVertexAttribPointer(matshinLoc, 1, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(matshinLoc);
    std::cout << "Activated Matshin Attribute" << std::endl;

    // VBO[7]: tangents (vec3 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[7]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_tangents(), GL_STATIC_DRAW);
    glVertexAttribPointer(tangentLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(tangentLoc);
    std::cout << "Activated Tangent Attribute" << std::endl;

    // VBO[8]: bitangents (vec3 per vertex)
    glBindBuffer(GL_ARRAY_BUFFER, VBO[8]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*model.faces().size() * 3 * 3, model.VBO_bitangents(), GL_STATIC_DRAW);
    glVertexAttribPointer(bitangentLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(bitangentLoc);
    std::cout << "Activated Bitangent Attribute" << std::endl;

    glBindVertexArray(0);

    // Load diffuse texture
    textureID = 0;
    if (!model.textureName.empty())
    {
        QImage img(model.textureName.c_str());
        if (img.isNull())
        {
            std::cout << "WARNING: Could not load texture: " << model.textureName << std::endl;
        }
        else
        {
            img = img.convertToFormat(QImage::Format_RGBA8888).mirrored();
            glGenTextures(1, &textureID);
            glBindTexture(GL_TEXTURE_2D, textureID);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                         img.width(), img.height(), 0,
                         GL_RGBA, GL_UNSIGNED_BYTE, img.bits());
            glGenerateMipmap(GL_TEXTURE_2D);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glBindTexture(GL_TEXTURE_2D, 0);
            std::cout << "Loaded texture: " << model.textureName << std::endl;
        }
    }
    else
    {
        std::cout << "TEXTURE NOT FOUND" << std::endl;
    }

    // Load normal/bump map
    bumpID = 0;
    if (!model.bumpName.empty())
    {
        QImage bmp(model.bumpName.c_str());
        if (bmp.isNull())
        {
            std::cout << "WARNING: Could not load bump map: " << model.bumpName << std::endl;
        }
        else
        {
            bmp = bmp.convertToFormat(QImage::Format_RGBA8888).mirrored();
            glGenTextures(1, &bumpID);
            glBindTexture(GL_TEXTURE_2D, bumpID);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                         bmp.width(), bmp.height(), 0,
                         GL_RGBA, GL_UNSIGNED_BYTE, bmp.bits());
            glGenerateMipmap(GL_TEXTURE_2D);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glBindTexture(GL_TEXTURE_2D, 0);
            std::cout << "Loaded bump map: " << model.bumpName << std::endl;
        }
    }
    else
    {
        std::cout << "BUMP MAP NOT FOUND" << std::endl;
    }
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
    glUniform3fv(lightPosLoc,1,&lightPos[0]);
    std::cout << "declared lightPos" << std::endl;

    // Bind diffuse texture (unit 0)
    if (textureID != 0 && useTexture)
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glUniform1i(texMapLoc, 0);
        glUniform1i(hasTextureLoc, 1);
    }
    else
    {
        glUniform1i(hasTextureLoc, 0);
    }

    // Bind normal/bump map (unit 1)
    if (bumpID != 0 && useNormal)
    {
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, bumpID);
        glUniform1i(bumpMapLoc, 1);
        glUniform1i(hasBumpMapLoc, 1);
    }
    else
    {
        glUniform1i(hasBumpMapLoc, 0);
    }

    glBindVertexArray(VAO1);
    glDrawArrays(GL_TRIANGLES, 0, model.faces().size()*3);
    glBindVertexArray(0);

    // Unbind textures
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);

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

void ModelResource::setlightPos(glm::vec3 _lightpos)
{
    lightPos=_lightpos;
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

float ModelResource::findHeight()
{
    return AABB[1].y - AABB[0].y;
}   

void ModelResource::setUseTexture(bool use)
{
    useTexture = use;
}

void ModelResource::setUseNormal(bool use)
{
    useNormal = use;
}

