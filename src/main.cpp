#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <stdexcept>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include "init.h"
#include "views/app.h"
#include "utils/logs.h"
#include "controllers/windowContextProvider.h"

using namespace std;

int main()
{
    logInfo("Starting application...");
    GLFWwindow* window = initializeGlfwWindow();
    if (window == NULL)
    {
        logError("Failed to create GLFW window.");
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    logInfo("Window opened succesfully.");

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        logError("Failed to initialize GLAD.");
        glfwTerminate();
        return -1;
    }

    setupInitialViewport(window);
    glfwSetFramebufferSizeCallback(window, onWindowResize); // handle resize
    
    setupImGui(window);
    setupIconPack();
    logInfo("UI framework ready.");

    try
    {
        WindowContextProvider windowContextProvider = WindowContextProvider(window);
        WindowContextProvider::setInstance(&windowContextProvider);
        App app = App();

        while(!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            // Rendering here
            app.render();

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            glfwSwapBuffers(window);
        }
        
        logInfo("Closing application...");
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        glfwTerminate();
    }
    catch (const exception& e)
    {
        logError("Critical exception catch, causing application crash.");
        logError(e.what());
        return -1;
    }

    return 0;
}
