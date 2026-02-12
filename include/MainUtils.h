#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <filesystem>

enum TopicID
{
    MTG,
    MTS,
    DE,
    PH,
    GP,
    FR,
    CH,
    WR,
    EN,
    IDAF,
    IDPA,
    NO_TOPIC
};

TopicID stringToTopicID(std::string in);
std::string TopicIDToString(TopicID in);

struct Exam
{
    std::string name = "";
    float grade = 0.0f;
    int season = 0;
    TopicID topic_id = NO_TOPIC;
    bool confirmed = true;;
    int weight = 100;
    void print()
    {
        printf("name: %s, grade:%f, season:%i, topic id: %s, confirmed: %f, weight: %i \n",name.c_str(),grade,season,TopicIDToString(topic_id).c_str(),confirmed,weight);
    }
};

class Topic
{
public:
    TopicID id = NO_TOPIC;
    int weight = 100;
    std::vector<Exam> exams;
};

class GradeCalculator
{
private:
public:
    std::vector<Exam> all_exams = {};
    GradeCalculator(std::vector<Exam> exams);
    ~GradeCalculator();
    std::vector<Topic> topics;

    // Adds exams to Topics
    void addExams(std::vector<Exam> exams);
    // Overrides all exams for topics with the provided list (they have to be in the list)
    void setExams(std::vector<Exam> exams);
    // Adds a singe exam to a topic
    void addExam(Exam exam);
    // Returns the average grade for a specific topic
    float getAvgTopicGrade(Topic top, int season);
    // Returns the grade Needed for input grade
    float getGradeNeeded(Topic top, int season,float gradeWanted);
};

class Loader
{

private:

public:
    static std::filesystem::path CSVPath;

    static std::vector<std::string> getCsvLines(std::string path);
    static Exam stringToExam(std::string in);
    static std::string examToCSVString(Exam exam);
    static std::vector<Exam> examsFromCSV(std::string path);
    static bool appendExamCSV(std::string path,Exam exam);

};
