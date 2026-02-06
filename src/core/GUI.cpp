#include <GUI.h>

MainGUI::MainGUI(/* args */)
{
}

MainGUI::~MainGUI()
{
}

void MainGUI::renderUI()
{
    showMainMenuBar();
    showCSVWindow();

}

void MainGUI::showCSVWindow()
{
    if(!csvWindowEnabled)
        return;
    ImGui::Begin("CSV Manager");
    static char buf1[128] = "C:\\Dev\\Repos\\CPPNotenrechner\\data\\daten.csv"; ImGui::InputText("Path", buf1, IM_ARRAYSIZE(buf1));
    if(ImGui::Button("Open"))
        exams = Loader::examsFromCSV(std::string(buf1));
    ImGui::Separator();
    if(!exams.empty())
    {

        if (ImGui::BeginTable("Exams", 3))
            {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("Exam Name");

                ImGui::TableNextColumn();
                ImGui::Text("Grade");
                for (Exam ex : exams)
                {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::Text(ex.name.c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%f", ex.grade);
                }
                ImGui::EndTable();
            }
    }
    ImGui::End();
}


void MainGUI::showMainMenuBar()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if(ImGui::BeginMenu("CSV"))
            {
                if(ImGui::MenuItem("CSV-Manager"))
                {
                    csvWindowEnabled = !csvWindowEnabled;
                }
                ImGui::EndMenu();
            }
            
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit"))
        {
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {}
            if (ImGui::MenuItem("Redo", "Ctrl+Y", false, false)) {} // Disabled item
            ImGui::Separator();
            if (ImGui::MenuItem("Cut", "Ctrl+X")) {}
            if (ImGui::MenuItem("Copy", "Ctrl+C")) {}
            if (ImGui::MenuItem("Paste", "Ctrl+V")) {}
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}