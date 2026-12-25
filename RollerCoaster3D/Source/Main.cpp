#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "../Header/Util.h"

int main()
{
    if (!glfwInit()) return endProgram("GLFW initialization failed.");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Roller Coaster 3D", monitor, NULL);
    if (window == NULL) return endProgram("Window creation failed.");
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return endProgram("GLEW initialization failed.");

    glfwSwapInterval(0);
    glEnable(GL_DEPTH_TEST);                 // blize tijelo zaklanja dalje

    glm::vec3 sky(0.5f, 0.75f, 0.95f);       // ujedno provjera da GLM radi
    glClearColor(sky.r, sky.g, sky.b, 1.0f);

    const double targetFrameTime = 1.0 / 75.0;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double frameStart = glfwGetTime();
        float dt = (float)(frameStart - lastTime);   
        if (dt > 0.05f) dt = 0.05f;
        lastTime = frameStart;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   

        // ovdje ce ici crtanje scene

        glfwSwapBuffers(window);
        glfwPollEvents();
        while (glfwGetTime() - frameStart < targetFrameTime) {}
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}