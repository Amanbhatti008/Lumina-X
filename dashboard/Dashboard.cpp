#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <vector>
#include <deque>
#include <numeric>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <cstdint>

// Simple metrics storage
struct Metrics {
    std::deque<float> latency_samples;
    uint64_t total_orders = 0;
    uint64_t total_trades = 0;
    float throughput = 0;
};

void StyleTerminal() {
    auto& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.06f, 0.94f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.20f, 0.25f, 0.29f, 0.55f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.WindowRounding = 5.0f;
    style.FrameRounding = 4.0f;
}

int main() {
    if (!glfwInit()) return 1;

    const char* glsl_version = "#version 130";
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Lumina-X: Performance Dashboard", NULL, NULL);
    if (window == NULL) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    StyleTerminal();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    Metrics metrics;
    // Simulated data for demonstration
    for(int i=0; i<100; ++i) metrics.latency_samples.push_back(400.0f + (rand() % 200));

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- Dashboard Content ---
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("Lumina-X Dashboard", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

        // Header
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "SYSTEM STATUS: OPERATIONAL");
        ImGui::SameLine(ImGui::GetWindowWidth() - 200);
        ImGui::Text("UPTIME: 00:04:23");
        ImGui::Separator();

        // Metrics Row
        ImGui::Columns(3, "MetricsColumns");
        ImGui::Text("THROUGHPUT");
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "1,245,302 ops/sec");
        ImGui::NextColumn();
        ImGui::Text("P99 LATENCY");
        ImGui::TextColored(ImVec4(1, 0.5f, 0, 1), "782 ns");
        ImGui::NextColumn();
        ImGui::Text("TOTAL TRADES");
        ImGui::TextColored(ImVec4(0.2f, 0.8f, 1, 1), "8,432,091");
        ImGui::Columns(1);
        ImGui::Separator();

        // Order Book Depth Visualization
        if (ImGui::BeginChild("OrderBook", ImVec2(ImGui::GetWindowWidth() * 0.4f, 0), true)) {
            ImGui::Text("ORDER BOOK DEPTH (LMNX)");
            static float bids[] = { 100, 150, 200, 300, 500, 450, 400, 350, 300, 250 };
            static float asks[] = { 50, 80, 120, 250, 480, 500, 420, 380, 320, 280 };
            
            ImGui::PlotHistogram("##Bids", bids, IM_ARRAYSIZE(bids), 0, "BIDS", 0.0f, 600.0f, ImVec2(0, 150));
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(1, 0, 0, 1));
            ImGui::PlotHistogram("##Asks", asks, IM_ARRAYSIZE(asks), 0, "ASKS", 0.0f, 600.0f, ImVec2(0, 150));
            ImGui::PopStyleColor();
            ImGui::EndChild();
        }

        ImGui::SameLine();

        // Latency Heatmap/Graph
        if (ImGui::BeginChild("Latency", ImVec2(0, 0), true)) {
            ImGui::Text("LATENCY PROFILE (NANOSECONDS)");
            std::vector<float> samples(metrics.latency_samples.begin(), metrics.latency_samples.end());
            ImGui::PlotLines("##LatencyGraph", samples.data(), samples.size(), 0, "ns", 300.0f, 1000.0f, ImVec2(0, 300));
            
            ImGui::Separator();
            ImGui::Text("Hardware Offload (FPGA Simulation): ACTIVE");
            ImGui::ProgressBar(0.85f, ImVec2(0.0f, 0.0f), "85% Load");
            ImGui::EndChild();
        }

        ImGui::End();
        // ------------------------

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
