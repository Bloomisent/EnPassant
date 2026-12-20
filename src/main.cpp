#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

#include <map>
#include <string>

std::map<std::string, void*> game_variables;

GLFWwindow* window;

int Init(void);
void ShutDown(void);

void UI(void);
void Root(void);
void PanelOne(void);
void PanelTwo(void);
void PanelThree(void);
void Render(void);

float sv = 0.5f; int c = 0; bool er = false; int ct = 0; const char* themes[] = { "Dark", "Light" }; float dc[3]  = { 0.45f, 0.28f, 0.12f }; float lc[3] = { 0.90f, 0.65f, 0.40f };
float bc[3] = { 0.18f, 0.18f, 0.18f }; float mc[3]  = { 0.60f, 0.10f, 0.60f };

int main() {
    if (Init() == 1) return 1;

    game_variables["slider_val"] = &sv;
    game_variables["counter"] = &c;
    game_variables["engine_running"] = &er;
    game_variables["current_theme"] = &ct;
    game_variables["themes"] = &themes;
    game_variables["dark_col"] = &dc;
    game_variables["light_col"] = &lc;
    game_variables["bg_col"] = &bc;
    game_variables["move_col"] = &mc;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        UI();

        Render();
    }

    // kill the little shits
    ShutDown();

    return 0;
}

int Init(void){
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(1280, 720, "EnPassant", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    return 0;
}

void ShutDown(void){
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return (void)0;
}

void UI(void){
    Root();
    return (void)0;
}

void Root(void){
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

    ImGuiWindowFlags host_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
                                    ImGuiWindowFlags_NoResize   | ImGuiWindowFlags_NoMove |
                                    ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("RootHost", nullptr, host_flags);
    ImGui::PopStyleVar();

    // 2. Resizable 2-Column Table (Left: Board + Engine | Right: Colours)
    ImGuiTableFlags table_flags = ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV;
    if (ImGui::BeginTable("MainLayout", 2, table_flags)) {
        ImGui::TableSetupColumn("LeftArea", ImGuiTableColumnFlags_WidthStretch, 0.78f);
        ImGui::TableSetupColumn("RightSidebar", ImGuiTableColumnFlags_WidthStretch, 0.22f);
        ImGui::TableNextRow();
        PanelOne();
        PanelTwo();
        PanelThree();
        ImGui::EndTable();
    }
    ImGui::End();
    return (void)0;
}
void PanelOne(void){
    ImGui::TableSetColumnIndex(0);

    // top panel
    ImGui::BeginChild("Chessboard", ImVec2(0, -190.0f), true);
    ImGui::TextDisabled("Chessboard");
    ImGui::Separator();

    // draw board
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 avail = ImGui::GetContentRegionAvail();
    float board_size = (avail.x < avail.y ? avail.x : avail.y) * 0.9f;
    ImVec2 origin = ImGui::GetCursorScreenPos();
    origin.x += (avail.x - board_size) * 0.5f;
    origin.y += (avail.y - board_size) * 0.5f;
    float sq = board_size / 8.0f;

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            bool is_light = (r + c) % 2 == 0;
            float* col = is_light ? (float*)game_variables["light_col"] : (float*)game_variables["dark_col"];
            ImU32 u32_col = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            ImVec2 p0(origin.x + c * sq, origin.y + r * sq);
            ImVec2 p1(p0.x + sq, p0.y + sq);
            draw_list->AddRectFilled(p0, p1, u32_col);
        }
    }
    ImGui::EndChild();
    return (void)0;
}
void PanelTwo(void){
    ImGui::BeginChild("Bottom", ImVec2(0, 0), true);
    if (ImGui::BeginTabBar("BottomTabs")) {
        if (ImGui::BeginTabItem("FEN")) {
            ImGui::TextWrapped("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
            if (ImGui::Button("Copy FEN")) {
                ImGui::SetClipboardText("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Engine")) {
            ImGui::Text("Stockfish 14");
            bool* engine_running = (bool*)game_variables["engine_running"];
            if (ImGui::Button(engine_running ? "Stop engine" : "Start engine")) {
                *engine_running = !*engine_running;
            }
            ImGui::Text("Depth: 30");
            ImGui::Text("Score: -4.76");
            ImGui::TextWrapped("Ke6 f4 d6 fxe5 dxe5 Qe2 Ke7 b4 Bd4 c3 Bb6 d4 exd4 Qf3 Ke8 O-O Qf6");
            if (ImGui::Button("Copy to clipboard")) {
                ImGui::SetClipboardText("Ke6 f4 d6 fxe5 dxe5 Qe2 Ke7...");
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::EndChild();
    return (void)0;
}
void PanelThree(void){
    ImGui::TableSetColumnIndex(1);
    ImGui::BeginChild("Colours", ImVec2(0, 0), true);
    ImGui::TextDisabled("Colours");
    ImGui::Separator();

    ImGui::Combo("Theme", (int*)game_variables["current_theme"], (char**)game_variables["themes"], IM_ARRAYSIZE((char**)game_variables["themes"]) + 1);
    ImGui::ColorEdit3("Background colour", (float*)game_variables["bg_col"], ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit3("Dark square colour", (float*)game_variables["dark_col"], ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit3("Light square colour", (float*)game_variables["light_col"], ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit3("Legal move colour", (float*)game_variables["move_col"], ImGuiColorEditFlags_NoInputs);
    ImGui::EndChild();
    return (void)0;
}

void Render(void){
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
    return (void)0;
}
