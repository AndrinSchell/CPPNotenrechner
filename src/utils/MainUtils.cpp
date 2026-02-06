#include "MainUtils.h"

std::vector<std::string> Loader::getCsvLines(std::string path)
{
    std::vector<std::string> lines;
    std::string line;
    std::ifstream inFile(path);
    if(!inFile.is_open())
    {
        std::cerr << "Error: CSV did not open" << std::endl;
        lines = std::vector<std::string>();
        return lines;
    }
    while (std::getline(inFile, line)) {
        if (inFile.bad() || inFile.fail()) {
            break;
        }
        lines.push_back(line);
    }
    std::cout << (lines[1]) << std::endl;
    return lines;
}

/*
Pr�fung;Fach;Note;Gewichtung ;Semester
CH1;CH;5.5;1;1
*/
Exam Loader::stringToExam(std::string in)
{
    std::stringstream stream(in);
    char del = ';';
    std::vector<std::string> vals;
    std::string val;
    while (std::getline(stream, val, del))
    {
        vals.push_back(val);
    }

    Exam result;
    result.name     = vals[0];
    result.grade    = std::stof(vals[2]);
    result.weight   = std::stof(vals[3]) * 100;
    result.season   = std::stof(vals[4]);

    if (vals[1] == "CH")
    {
        result.topic_id = CH;
    }else 
    if (vals[1] == "DE")
    {
        result.topic_id = DE;
    }else
    if (vals[1] == "MTG")
    {
        result.topic_id = MTG;
    }else 
    if (vals[1] == "MTS")
    {
        result.topic_id = MTS;
    }
    else 
    if (vals[1] == "WR")
    {
        result.topic_id = WR;
    }else 
    if (vals[1] == "PH")
    {
        result.topic_id = PH;
    }else
    if (vals[1] == "EN")
    {
        result.topic_id = EN;
    }else 
    if (vals[1] == "FR")
    {
        result.topic_id = FR;
    }
    else
    {
        result.topic_id = NO_TOPIC;
    }
    result.print();
    return result;
}
std::vector<Exam> Loader::examsFromCSV(std::string path)
{
    std::vector<Exam> Exams;
    bool skipHeader = true;
    for(std::string line : getCsvLines(path))
    {
        if(skipHeader)
        {
            skipHeader = false;
            continue;
        }
        Exams.push_back(stringToExam(line));
    }

    return std::vector<Exam>();
}