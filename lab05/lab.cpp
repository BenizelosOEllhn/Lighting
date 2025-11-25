// Include C++ headers
#include <iostream>
#include <string>
#include <vector>
#include <stdio.h>

// Include GLEW
#include <GL/glew.h>

// Include GLFW
#include <GLFW/glfw3.h>

// Include GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Shader loading utilities and other
#include <common/shader.h>
#include <common/util.h>
#include <common/camera.h>
#include <common/model.h>
#include <common/texture.h>

using namespace std;
using namespace glm;

// Function prototypes
void initialize();
void createContext();
void mainLoop();
void free();

#define W_WIDTH 1024
#define W_HEIGHT 768
#define TITLE "Lab 05"

// Global variables
GLFWwindow* window;
Camera* camera;
GLuint shaderProgram;
GLuint phongProgram, gouraudProgram, flatProgram;
GLuint phong_Ka_loc, phong_Kd_loc, phong_Ks_loc, phong_Ns_loc;
GLuint gouraud_Ka_loc, gouraud_Kd_loc, gouraud_Ks_loc, gouraud_Ns_loc;
GLuint flat_Ka_loc,    flat_Kd_loc,    flat_Ks_loc,    flat_Ns_loc;
// Phong uniform locations
GLuint phong_P, phong_V, phong_M;
GLuint phong_lightPos;
GLuint phong_lightColorLoc, phong_lightPowerLoc;
GLuint phong_diffuseSampler, phong_specularSampler;
// Gouraud uniform locations
GLuint gouraud_P, gouraud_V, gouraud_M;
GLuint gouraud_lightPos;
// Flat uniform locations
GLuint flat_P, flat_V, flat_M;
GLuint flat_lightPos;
GLuint projectionMatrixLocation, viewMatrixLocation, modelMatrixLocation;
GLuint lightLocation;
GLuint lightColorLoc;
GLuint lightPowerLoc;
GLuint diffuseColorSampler, specularColorSampler;
GLuint diffuseTexture, specularTexture;
std::vector<vec3> objVertices, objNormals;
std::vector<vec2> objUVs;
Drawable* triangle;
Drawable* obj;

//#define RENDER_TRIANGLE

void createContext()
{
    // Create and compile our GLSL program from the shaders
    // shaderProgram = loadShaders("PhongShading.vertexshader", "PhongShading.fragmentshader");
    // Homework 2: implement Gouraud shading.
    // shaderProgram = loadShaders("GouraudShading.vertexshader", "GouraudShading.fragmentshader");
    // Homework 3: implement flat shading.
    // shaderProgram = loadShaders("FlatShading.vertexshader", "FlatShading.fragmentshader");
    //
    // Homework 6A: use three separate shader programs (Phong, Gouraud, Flat)
    phongProgram   = loadShaders("PhongShading.vertexshader",   "PhongShading.fragmentshader");
    gouraudProgram = loadShaders("GouraudShading.vertexshader", "GouraudShading.fragmentshader");
    flatProgram    = loadShaders("FlatShading.vertexshader",    "FlatShading.fragmentshader");


    // Task 6.2: load diffuse and specular texture maps
    diffuseTexture = loadSOIL("suzanne_diffuse.bmp");
    specularTexture = loadSOIL("suzanne_specular.bmp");

    // Task 6.3: get a pointer to the texture samplers (diffuseColorSampler, specularColorSampler)
    // (χρησιμοποιούνται μόνο από το Phong shader πλέον)
    diffuseColorSampler  = glGetUniformLocation(phongProgram, "diffuseColorSampler");
    specularColorSampler = glGetUniformLocation(phongProgram, "specularColorSampler");

    // Homework 5: light properties (Phong)
    phong_lightColorLoc = glGetUniformLocation(phongProgram, "light_color_uniform");
    phong_lightPowerLoc = glGetUniformLocation(phongProgram, "light_power_uniform");

    // get pointers to the uniform variables (Phong)
    phong_P        = glGetUniformLocation(phongProgram, "P");
    phong_V        = glGetUniformLocation(phongProgram, "V");
    phong_M        = glGetUniformLocation(phongProgram, "M");
    phong_lightPos = glGetUniformLocation(phongProgram, "light_position_worldspace");

    // Homework 4: material uniforms (Phong)
    phong_Ka_loc = glGetUniformLocation(phongProgram, "Ka_uniform");
    phong_Kd_loc = glGetUniformLocation(phongProgram, "Kd_uniform");
    phong_Ks_loc = glGetUniformLocation(phongProgram, "Ks_uniform");
    phong_Ns_loc = glGetUniformLocation(phongProgram, "Ns_uniform");

    gouraud_Ka_loc = glGetUniformLocation(gouraudProgram, "Ka_uniform");
    gouraud_Kd_loc = glGetUniformLocation(gouraudProgram, "Kd_uniform");
    gouraud_Ks_loc = glGetUniformLocation(gouraudProgram, "Ks_uniform");
    gouraud_Ns_loc = glGetUniformLocation(gouraudProgram, "Ns_uniform");

    flat_Ka_loc = glGetUniformLocation(flatProgram, "Ka_uniform");
    flat_Kd_loc = glGetUniformLocation(flatProgram, "Kd_uniform");
    flat_Ks_loc = glGetUniformLocation(flatProgram, "Ks_uniform");
    flat_Ns_loc = glGetUniformLocation(flatProgram, "Ns_uniform");


    // Gouraud uniforms
    gouraud_P        = glGetUniformLocation(gouraudProgram, "P");
    gouraud_V        = glGetUniformLocation(gouraudProgram, "V");
    gouraud_M        = glGetUniformLocation(gouraudProgram, "M");
    gouraud_lightPos = glGetUniformLocation(gouraudProgram, "light_position_worldspace");

    // Flat uniforms
    flat_P        = glGetUniformLocation(flatProgram, "P");
    flat_V        = glGetUniformLocation(flatProgram, "V");
    flat_M        = glGetUniformLocation(flatProgram, "M");
    flat_lightPos = glGetUniformLocation(flatProgram, "light_position_worldspace");

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // triangle
    // Task 1: visualize a triangle facing towards the +z direction.
    // Task 1.1: define the triangle’s vertex positions
    vector<vec3> triangleVertices = {
        vec3(-1.5, -1.5, 0),
        vec3(0.0, 1.5, 0.0),
        vec3(1.5, -1.5, 0.0)
    };
    // Add other vertices
    //triangleVertices.push_back(vec3(...));

    // Task 1.2: define the triangle’s vertex normals
    vector<vec3> triangleNormals = {
        vec3(0, 0, 1),
        vec3(0, 0, 1),
        vec3(0, 0, 1)
    };

    // Task 1.3: construct the triangle as a Drawable
    triangle = new Drawable(triangleVertices, VEC_VEC2_DEFAULT_VALUE, triangleNormals);


    // obj
    // Task 1.4: construct the object (Suzanne) as a Drawable
    obj = new Drawable("earth.obj");


    // Homework 7: Load the obj's vertices and UVs using loadOBJWithTiny.
    // Ignore the normals returned by loadOBJWithTiny and try to compute them yourself.
    // loadOBJWithTiny("suzanne.obj", objVertices, objUVs, objNormals);
    // loadOBJWithTiny("earth.obj", objVertices, objUVs, objNormals);
}



void free()
{
    glDeleteTextures(1, &diffuseTexture);
    glDeleteTextures(1, &specularTexture);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
}

void mainLoop()
{
    glm::vec3 lightPos   = glm::vec3(0, 0, 4);
    glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f); // white
    float lightPower     = 10000.0f;

    // Gold material (will be used for Phong)
    glm::vec4 gold_Ka(0.24725f, 0.1995f, 0.0745f, 1.0f);
    glm::vec4 gold_Kd(0.75164f, 0.60648f, 0.22648f, 1.0f);
    glm::vec4 gold_Ks(0.628281f, 0.555802f, 0.366065f, 1.0f);
    float      gold_Ns = 51.2f;

    do
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // camera
        camera->update();
        mat4 projectionMatrix = camera->projectionMatrix;
        mat4 viewMatrix       = camera->viewMatrix;

        // Homework 5: Light controls
        // Move light position
        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) lightPos.x -= 0.05f;
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) lightPos.x += 0.05f;

        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) lightPos.y += 0.05f;
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) lightPos.y -= 0.05f;

        if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) lightPos.z += 0.05f;
        if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) lightPos.z -= 0.05f;

        // RED increase/decrease
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) lightColor.r += 0.01f;
        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) lightColor.r -= 0.01f;
        if (lightColor.r < 0.0f) lightColor.r = 0.0f;
        if (lightColor.r > 1.0f) lightColor.r = 1.0f;

        // GREEN
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) lightColor.g += 0.01f;
        if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) lightColor.g -= 0.01f;
        if (lightColor.g < 0.0f) lightColor.g = 0.0f;
        if (lightColor.g > 1.0f) lightColor.g = 1.0f;

        // BLUE
        if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) lightColor.b += 0.01f;
        if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS) lightColor.b -= 0.01f;
        if (lightColor.b < 0.0f) lightColor.b = 0.0f;
        if (lightColor.b > 1.0f) lightColor.b = 1.0f;

        // Light power (brightness)
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)         lightPower += 500.0f;
        if (glfwGetKey(window, GLFW_KEY_SEMICOLON) == GLFW_PRESS) lightPower -= 5.0f;
        if (lightPower < 1.0f) lightPower = 1.0f;

        // HW6A — DRAW 3 SUZANNE MODELS WITH DIFFERENT SHADERS
        // bind object VAO once (can also bind before each draw, δεν πειράζει)
        obj->bind();

        // 1) PHONG SHADING (LEFT) - GOLD
        glUseProgram(phongProgram);

        glUniformMatrix4fv(phong_P, 1, GL_FALSE, &projectionMatrix[0][0]);
        glUniformMatrix4fv(phong_V, 1, GL_FALSE, &viewMatrix[0][0]);
        mat4 modelPhong = translate(mat4(1.0f), vec3(-4.0f, 0.0f, 0.0f));
        glUniformMatrix4fv(phong_M, 1, GL_FALSE, &modelPhong[0][0]);

        glUniform3f(phong_lightPos, lightPos.x, lightPos.y, lightPos.z);
        glUniform3f(phong_lightColorLoc, lightColor.x, lightColor.y, lightColor.z);
        glUniform1f(phong_lightPowerLoc, lightPower);

        // Gold material uniforms
        glUniform4f(phong_Ka_loc, gold_Ka.x, gold_Ka.y, gold_Ka.z, gold_Ka.w);
        glUniform4f(phong_Kd_loc, gold_Kd.x, gold_Kd.y, gold_Kd.z, gold_Kd.w);
        glUniform4f(phong_Ks_loc, gold_Ks.x, gold_Ks.y, gold_Ks.z, gold_Ks.w);
        glUniform1f(phong_Ns_loc, gold_Ns);

        // Task 6.4: bind textures (even if not used for material now, it's ok)
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseTexture);
        glUniform1i(diffuseColorSampler, 0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularTexture);
        glUniform1i(specularColorSampler, 1);

        obj->draw();

        // 2) GOURAUD SHADING (CENTER)
        glUseProgram(gouraudProgram);

        glUniformMatrix4fv(gouraud_P, 1, GL_FALSE, &projectionMatrix[0][0]);
        glUniformMatrix4fv(gouraud_V, 1, GL_FALSE, &viewMatrix[0][0]);
        mat4 modelGouraud = mat4(1.0f);
        glUniformMatrix4fv(gouraud_M, 1, GL_FALSE, &modelGouraud[0][0]);
        glUniform3f(gouraud_lightPos, lightPos.x, lightPos.y, lightPos.z);

        glUniform4f(gouraud_Ka_loc, gold_Ka.x, gold_Ka.y, gold_Ka.z, gold_Ka.w);
        glUniform4f(gouraud_Kd_loc, gold_Kd.x, gold_Kd.y, gold_Kd.z, gold_Kd.w);
        glUniform4f(gouraud_Ks_loc, gold_Ks.x, gold_Ks.y, gold_Ks.z, gold_Ks.w);
        glUniform1f(gouraud_Ns_loc, gold_Ns);

        obj->draw();

        // 3) FLAT SHADING (RIGHT)
        glUseProgram(flatProgram);

        glUniformMatrix4fv(flat_P, 1, GL_FALSE, &projectionMatrix[0][0]);
        glUniformMatrix4fv(flat_V, 1, GL_FALSE, &viewMatrix[0][0]);
        mat4 modelFlat = translate(mat4(1.0f), vec3(4.0f, 0.0f, 0.0f));
        glUniformMatrix4fv(flat_M, 1, GL_FALSE, &modelFlat[0][0]);
        glUniform3f(flat_lightPos, lightPos.x, lightPos.y, lightPos.z);

        glUniform4f(flat_Ka_loc, gold_Ka.x, gold_Ka.y, gold_Ka.z, gold_Ka.w);
        glUniform4f(flat_Kd_loc, gold_Kd.x, gold_Kd.y, gold_Kd.z, gold_Kd.w);
        glUniform4f(flat_Ks_loc, gold_Ks.x, gold_Ks.y, gold_Ks.z, gold_Ks.w);
        glUniform1f(flat_Ns_loc, gold_Ns);

        obj->draw();
        glfwSwapBuffers(window);
        glfwPollEvents();

    } while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
             glfwWindowShouldClose(window) == 0);
}


void initialize()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        throw runtime_error("Failed to initialize GLFW\n");
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // To make MacOS happy
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Open a window and create its OpenGL context
    window = glfwCreateWindow(W_WIDTH, W_HEIGHT, TITLE, NULL, NULL);
    if (window == NULL)
    {
        glfwTerminate();
        throw runtime_error(string(string("Failed to open GLFW window.") +
            " If you have an Intel GPU, they are not 3.3 compatible." +
            "Try the 2.1 version.\n"));
    }
    glfwMakeContextCurrent(window);

    // Start GLEW extension handler
    glewExperimental = GL_TRUE;

    // Initialize GLEW
    if (glewInit() != GLEW_OK)
    {
        glfwTerminate();
        throw runtime_error("Failed to initialize GLEW\n");
    }

    // Ensure we can capture the escape key being pressed below
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    // Hide the mouse and enable unlimited movement
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Set the mouse at the center of the screen
    glfwPollEvents();
    glfwSetCursorPos(window, W_WIDTH / 2, W_HEIGHT / 2);

    // Gray background color
    glClearColor(0.5f, 0.5f, 0.5f, 0.0f);

    // Enable depth test
    glEnable(GL_DEPTH_TEST);
    // Accept fragment if it closer to the camera than the former one
    glDepthFunc(GL_LESS);

    // enable blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // enable textures
    glEnable(GL_TEXTURE_2D);

    // Log
    logGLParameters();

    // Create camera
    camera = new Camera(window);
}

int main(void)
{
    try
    {
        initialize();
        createContext();
        mainLoop();
        free();
    }
    catch (exception& ex)
    {
        cout << ex.what() << endl;
        getchar();
        free();
        return -1;
    }

    return 0;
}
