#pragma once
#include <imgui.h>
#include <MainUtils.h>
#include <filesystem>

class MainGUI
{
private:
    bool csvWindowEnabled = false;
    bool addWindowEnabled = false;
    bool neededCalcEnabled = true;

    std::vector<Exam> exams;
public:

    MainGUI(GradeCalculator& Calc);
    ~MainGUI();

    bool reload_exams = false;
    void renderUI();
    void showMainMenuBar();
    void showCSVWindow();
    void showSummaryWindow();
    void showExamTable();
    void showSummaryTable();
    void showAddWindow();
    void showNeededCalcWindow();
    GradeCalculator *gradeCalc;
};


