#include <GUI.h>


MainGUI::MainGUI(GradeCalculator& calc)
{
    gradeCalc = &calc;
}

MainGUI::~MainGUI()
{
}

void MainGUI::renderUI()
{
    if(reload_exams)
    {
        gradeCalc->all_exams = Loader::examsFromCSV(Loader::CSVPath.string());
        gradeCalc->setExams(gradeCalc->all_exams);
        reload_exams = false;
    }
    showMainMenuBar();
    showCSVWindow();
    showSummaryWindow();
    showAddWindow();
    showNeededCalcWindow();
}

void MainGUI::showExamTable()
{
    if(!gradeCalc->all_exams.empty())
    {
        if (ImGui::BeginTable("Exams", 2))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("Exam Name");
            ImGui::TableNextColumn();
            ImGui::Text("Grade");
            for (Exam ex : gradeCalc->all_exams)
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
    else
    {
        ImGui::Text("No exams loaded");
    }
}

void MainGUI::showCSVWindow()
{
    if(!csvWindowEnabled)
        return;
    ImGui::Begin("CSV Manager");
    ImGui::Text("Enter a path to the new csv file or edit the one in the shown path.");
    
    static char buf1[128] = ""; 
    snprintf(buf1, sizeof(buf1), "%s", Loader::CSVPath.string().c_str());
    ImGui::InputText("Path", buf1, IM_ARRAYSIZE(buf1));
    if(ImGui::Button("Load"))
        gradeCalc->setExams(Loader::examsFromCSV(std::string(buf1)));
    ImGui::Separator();
    if(ImGui::CollapsingHeader("Exams Loaded"))
    {
        showExamTable();
    }
    ImGui::End();
}

void MainGUI::showSummaryWindow()
{
    ImGui::Begin("Summary");
    showSummaryTable();

    if(ImGui::CollapsingHeader("Exams"))
    {
        showExamTable();
    }
    ImGui::End();

}

void MainGUI::showSummaryTable()
{
    if(gradeCalc->all_exams.empty())
    {
        ImGui::Text("No exams loaded");
        return;
    }
    
    if (ImGui::BeginTable("Zusammefassung", 6))
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::Text("Fach");
        ImGui::TableNextColumn();
        ImGui::Text("Schnitt S1");
        ImGui::TableNextColumn();
        ImGui::Text("3.75 mit (S1)");
        ImGui::TableNextColumn();
        ImGui::Text("Schnitt S2");
        ImGui::TableNextColumn();
        ImGui::Text("3.75 mit (S2)");
        ImGui::TableNextColumn();
        ImGui::Text("Prüfungen");
        for (Topic topic : gradeCalc->topics)
        {

            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text(TopicIDToString(topic.id).c_str());
            ImGui::TableNextColumn();
            float avgS1 = gradeCalc->getAvgTopicGrade(topic, 1);
            if(avgS1 > 0)
                ImGui::Text("%.3f", avgS1);
            else
                ImGui::Text("");
            ImGui::TableNextColumn();
            float neededS1 = gradeCalc->getGradeNeeded(topic, 1,3.75);
            if(neededS1 > 0)
                ImGui::Text("%.3f", neededS1);
            else
                ImGui::Text("");                
            ImGui::TableNextColumn();
            float avgS2 = gradeCalc->getAvgTopicGrade(topic, 2);
            if(avgS2 > 0)
                ImGui::Text("%.3f", avgS2);
            else
                ImGui::Text("");  
            ImGui::TableNextColumn();                              
            float neededS2 = gradeCalc->getGradeNeeded(topic, 2,3.75);
            if(neededS2 > 0)
                ImGui::Text("%.3f", neededS2);
            else
                ImGui::Text("");                
            ImGui::TableNextColumn();
            ImGui::Text("%i", topic.exams.size());
        }
        ImGui::EndTable();
    }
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
        if (ImGui::BeginMenu("Exams"))
        {
            if(ImGui::MenuItem("Add"))
            {
                addWindowEnabled = !addWindowEnabled;
            }
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

void MainGUI::showAddWindow()
{
    if(!addWindowEnabled)
        return;
    static char bufName[128] = "";
    static float bufGrade = 0.0f;
    static Topic topicBuff;
    static int bufSeason = 0;
    static int bufWeight = 100;

    ImGui::Begin("Add Exam");
    ImGui::InputText("Exam Name",bufName,IM_ARRAYSIZE(bufName));
    if(ImGui::BeginCombo("Topic",TopicIDToString(topicBuff.id).c_str()))
    {
        for(Topic tp : gradeCalc->topics)
        {
            if(ImGui::Selectable(TopicIDToString(tp.id).c_str()))
            {
                topicBuff = tp;
            }
            if (tp.id == topicBuff.id)
            ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::InputFloat("Grade", &bufGrade);
    ImGui::InputInt("Weight %", &bufWeight);
    ImGui::InputInt("Season", &bufSeason);
    ImGui::Text("Please review values before adding, there is no validation.");
    if (ImGui::Button("Add Exam"))
    {
        Exam res = Exam();
        res.confirmed = true;
        res.name = bufName;
        res.grade = bufGrade;
        res.season = bufSeason;
        res.topic_id = topicBuff.id;
        Loader::appendExamCSV(Loader::CSVPath.string(), res);
        reload_exams = true;
    }
    
    ImGui::End();
}

void MainGUI::showNeededCalcWindow()
{
    if(!neededCalcEnabled)
        return;

    static Topic topicBuff;
    static float wantedBuff;
    static int seasonBuff;
    ImGui::Begin("Benötigte Note");
    if(ImGui::BeginCombo("Fach",TopicIDToString(topicBuff.id).c_str()))
    {
        for(Topic tp : gradeCalc->topics)
        {
            if(ImGui::Selectable(TopicIDToString(tp.id).c_str()))
            {
                topicBuff = tp;
            }
            if (tp.id == topicBuff.id)
            ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }  
    ImGui::InputFloat("Gewollte Note",&wantedBuff);
    ImGui::InputInt("Semester",&seasonBuff);
    static bool wasCalculated = false;
    static float res = 0.0f;
    if(ImGui::SmallButton("Berechne"))
    {
        res = gradeCalc->getGradeNeeded(topicBuff, seasonBuff, wantedBuff);
        wasCalculated = true;
    }
    if(wasCalculated)
    ImGui::Text("Benötigt: %f",res);

    ImGui::End();
}