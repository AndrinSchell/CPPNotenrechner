#pragma once
#include <imgui.h>
#include <MainUtils.h>

class MainGUI
{
private:
    bool csvWindowEnabled = false;

    std::vector<Exam> exams;
public:
    MainGUI(GradeCalculator& Calc);
    ~MainGUI();
    void renderUI();
    void showMainMenuBar();
    void showCSVWindow();
    void showSummaryWindow();
    void showExamTable();
    void showSummaryTable();
    GradeCalculator *gradeCalc;
};


