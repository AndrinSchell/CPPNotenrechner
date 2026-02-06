#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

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
    NO_TOPIC
};

struct Exam
{
    std::string name = "";
    float grade = 0.0f;
    int season = 0;
    TopicID topic_id = NO_TOPIC;
    bool confirmed = false;
    int weight = 100;
    void print()
    {
        printf("name: %s, grade:%f, season:%i, topic id: %i, confirmed: %f, weight: %i \n",name.c_str(),grade,season,topic_id,confirmed,weight);
    }
};

class Topic
{
public:
    TopicID id = NO_TOPIC;
    int weight = 100;
    std::vector<Exam> exams;
};



class Loader
{

private:

public:

    static std::vector<std::string> getCsvLines(std::string path);
    static Exam stringToExam(std::string in);
    static std::vector<Exam> examsFromCSV(std::string path);

};
