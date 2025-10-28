//#include "BadGL_main.hpp"
#include <cstddef>
#include <initializer_list>
#include <stack>
#include <stdio.h>
#include "BadGL_window.hpp"
#include "glad/gl.h"
#include <vector>
#include <iostream>
#include <numbers>
#include <format>
static GLuint compile_glsl_string(GLenum type, GLchar* const source)
{
    GLuint shader;
    if (!source)
        return 0;

    shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
           GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;
        }
    return shader;
}

int main(void)
{



    BadGL::BadWindow window{};
    BadGL::ScreenDimensions dimensions = window.getMonitorDimensions();
    //window.initialzeWindow(400,400, "Test");
    window.initializeWindow(dimensions.width,dimensions.height, "Test",1);
    float screendif = float(dimensions.height) / float(dimensions.width);

    BadGL::BadProgram program{ {R"(C:\Users\admin\source\repos\BadGL\demos\shaders\)",BadGL::BadShaderTypes::FragmentShader},
        {R"(C:\Users\admin\source\repos\BadGL\demos\shaders\)",BadGL::BadShaderTypes::VertexShader}
    };


    // Create VAO/VBO
    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    std::cout << "Screen Dimensions :" << dimensions.width << "," << dimensions.height << std::endl;

    float shape_edges = 6;
    // set this to be the number of vertices for the shape.
    
    float step = (2*std::numbers::pi)/shape_edges;
    std::vector<float> vertices;

    std::stack<std::vector<float>> last_verts({{0,0,0}});
    for(float x =0; x< shape_edges+1; x++)
    {
        std::vector<float> new_vertices = 
        {
            0.0f,0.0f,0.0f,
            std::cosf(step *x),std::sinf(step*x),0,
            
        };
        new_vertices.insert(new_vertices.begin(), last_verts.top().begin(),last_verts.top().end());

        last_verts.pop();
        last_verts.push({std::cosf(step *x),std::sinf(step*x),0,});
        vertices.insert(vertices.begin(), new_vertices.begin(),new_vertices.end());

    }
    std::vector<float> new_vertices ;


    vertices.insert(vertices.begin(), new_vertices.begin(),new_vertices.end());
    //create and bind verts and attributes

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
    glEnableVertexAttribArray(0);

    //glBindBuffer(GL_ARRAY_BUFFER, 0);


    glBindVertexArray(VAO);
    program.InitializeShaderHotReload();
    while(window.isOpen())
    {
        //glViewport(0, 0, dim.width, dim.height);  // <<— Important!
        window.scaleUp();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        program.HandleReload();
        // Use the shader program
        //glUseProgram(This->_shaderProgram);
                // Use the shader program
        glUseProgram(program.shaderProgram);

        // Bind the VAO
        // Bind the VAO
        //glBindVertexArray(This->_VAO);
        
        // Draw the triangle
        //This->_shader_functions.every_loop_function(This, &shaders);
        //glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES,0,vertices.size()/3);

        // Swap front and back buffers
        window.SwapBuffers();

        // Poll for and process events
        glfwPollEvents();  // Ensure This is called to handle window events

    }
    printf("BadGL Has Been Loaded!\n");
}