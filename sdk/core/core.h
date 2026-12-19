#pragma once

#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "backend.h"

#include <functional>
#include <vector>

class Window {
public:
    Window(int width = 400, int height = 300, const char* title = "Window", std::function<void()> drawCallback = nullptr);
    virtual ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void onDraw(std::function<void()> callback);
    bool isOpen() const;
    void close();
    void maximize();
    void drawFrame();

protected:
    virtual void draw() {}

private:
    GLFWwindow* handle = nullptr;
    ImGuiContext* ctx = nullptr;
    std::function<void()> drawFn;
};

class App {
public:
    App();
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    void setRoot(int width, int height, const char* title, std::function<void()> drawFn = nullptr);
    void setRoot(std::function<void()> drawFn);
    void maximize();

    void openWindow(std::function<void()> drawFn = nullptr);
    void openWindow(int width, int height, const char* title, std::function<void()> drawFn = nullptr);

    void run();

private:
    struct PendingWindow {
        int width;
        int height;
        const char* title;
        std::function<void()> drawFn;
    };

    Window* root = nullptr;
    std::vector<Window*> windows;
    // Create new windows between frames so the active context stays intact
    std::vector<PendingWindow> pending;
};

inline Window::Window(int width, int height, const char* title, std::function<void()> drawCallback)
    : drawFn(drawCallback) {
    // Needed on high DPI screens so the window matches UI scaling
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

    handle = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!handle) return;

    backend::applyWindowTheme(handle);
    backend::applyWindowIcon(handle);
    glfwMakeContextCurrent(handle);
    glfwSwapInterval(1);

    ctx = ImGui::CreateContext();
    ImGui::SetCurrentContext(ctx);
    ImGui::GetIO().IniFilename = nullptr;
    backend::applyDefaultFont();

    float scale = 1.0f;
    if (GLFWmonitor* monitor = glfwGetPrimaryMonitor()) {
        float detected = ImGui_ImplGlfw_GetContentScaleForMonitor(monitor);
        if (detected > 0.0f) scale = detected;
    }

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(scale);
    style.FontScaleDpi = scale;

    ImGui_ImplGlfw_InitForOpenGL(handle, true);
    ImGui_ImplOpenGL3_Init(nullptr);
}

inline Window::~Window() {
    if (!handle) return;

    glfwMakeContextCurrent(handle);
    ImGui::SetCurrentContext(ctx);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext(ctx);
    glfwDestroyWindow(handle);
}

inline void Window::onDraw(std::function<void()> callback) {
    drawFn = callback;
}

inline bool Window::isOpen() const {
    return handle != nullptr && !glfwWindowShouldClose(handle);
}

inline void Window::close() {
    if (handle) {
        glfwSetWindowShouldClose(handle, GLFW_TRUE);
    }
}

inline void Window::maximize() {
    if (handle) {
        glfwMaximizeWindow(handle);
    }
}

inline void Window::drawFrame() {
    if (!isOpen()) return;

    glfwMakeContextCurrent(handle);
    ImGui::SetCurrentContext(ctx);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(vp->WorkSize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 0.0f, 0.0f });

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::Begin("##Root", nullptr, flags);
    ImGui::PopStyleVar(3);

    draw();
    if (drawFn) drawFn();

    ImGui::End();
    ImGui::Render();

    int w = 0, h = 0;
    glfwGetFramebufferSize(handle, &w, &h);
    glViewport(0, 0, w, h);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(handle);
}

inline App::App() {
    glfwInit();
}

inline App::~App() {
    // Destroy windows before glfwTerminate while contexts are valid
    for (Window* w : windows) delete w;
    delete root;
    glfwTerminate();
}

inline void App::setRoot(int width, int height, const char* title, std::function<void()> drawFn) {
    delete root;
    root = new Window(width, height, title, drawFn);
}

inline void App::setRoot(std::function<void()> drawFn) {
    setRoot(800, 600, "LowFlow", drawFn);
}

inline void App::maximize() {
    if (root) {
        root->maximize();
    }
}

inline void App::openWindow(std::function<void()> drawFn) {
    openWindow(400, 300, "Window", drawFn);
}

inline void App::openWindow(int width, int height, const char* title, std::function<void()> drawFn) {
    if (!root) return;
    pending.push_back({ width, height, title, drawFn });
}

inline void App::run() {
    if (!root) return;

    while (root->isOpen()) {
        glfwPollEvents();
        root->drawFrame();

        for (size_t i = 0; i < windows.size();) {
            if (windows[i]->isOpen()) {
                windows[i]->drawFrame();
                ++i;
            } else {
                delete windows[i];
                windows.erase(windows.begin() + i);
            }
        }

        for (const auto& req : pending) {
            windows.push_back(new Window(req.width, req.height, req.title, req.drawFn));
        }
        pending.clear();
    }
}
