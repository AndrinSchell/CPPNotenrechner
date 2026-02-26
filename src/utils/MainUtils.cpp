#include "MainUtils.h"

std::filesystem::path Loader::CSVPath;

TopicID stringToTopicID(std::string in)
{
    if (in == "CH")
    {
        return CH;
    }else 
    if (in == "DE")
    {
        return DE;
    }else
    if (in == "MTG")
    {
        return MTG;
    }else 
    if (in == "MTS")
    {
        return MTS;
    }
    else 
    if (in == "WR")
    {
        return WR;
    }else 
    if (in == "PH")
    {
        return PH;
    }else
    if (in == "EN")
    {
        return EN;
    }else 
    if (in == "FR")
    {
        return FR;
    }else 
    if (in == "IDAF")
    {
        return IDAF;
    }else 
    if (in == "GP")
    {
        return GP;
    }else
    if (in == "IDPA")
    {
        return IDPA;
    }
    else
    {
        printf("Warning topic: %s not handled \n",in.c_str());
        return NO_TOPIC;
    }
}
std::string TopicIDToString(TopicID in)
{
    if (in == CH)
    {
        return "CH";
    }else 
    if (in == DE)
    {
        return "DE";
    }else
    if (in == MTG)
    {
        return "MTG";
    }else 
    if (in == MTS)
    {
        return "MTS";
    }
    else 
    if (in == WR)
    {
        return "WR";
    }else 
    if (in == PH)
    {
        return "PH";
    }else
    if (in == EN)
    {
        return "EN";
    }else 
    if (in == FR)
    {
        return "FR";
    }
    else 
    if (in == IDAF)
    {
        return "IDAF";
    }else 
    if (in == GP)
    {
        return "GP";
    }else
    if (in == IDPA)
    {
        return "IDPA";
    }
    else
    {
        return "NO_TOPIC";
    }
}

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
    inFile.close();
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
    result.weight   = std::stof(vals[3]) * 100.0f;
    result.season   = std::stof(vals[4]);

    result.topic_id = stringToTopicID(vals[1]);
    return result;
}

std::string Loader::examToCSVString(Exam exam)
{
    //Pr�fung;Fach;Note;Gewichtung ;Semester
    char del = ';';
    std::string result = "";
    result += exam.name+del;
    result += TopicIDToString(exam.topic_id)+del;
    result += std::to_string(exam.grade)+del;
    result += std::to_string(exam.weight/100)+del;
    result += std::to_string(exam.season)+del;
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
    return Exams;
}

bool Loader::appendExamCSV(std::string path,Exam exam)
{
    std::ofstream outFile(path,std::ios_base::app);
    outFile << examToCSVString(exam) << std::endl;
    outFile.close();
    
    return true;
}

GradeCalculator::GradeCalculator(std::vector<Exam> exams)
{
    Topic topic = Topic();
    topic.id = PH;
    topic.weight = 66;
    topics.push_back(topic);

    topic.id = CH;
    topic.weight = 33;
    topics.push_back(topic);

    topic.id = GP;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = MTG;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = MTS;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = DE;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = EN;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = FR;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = IDAF;
    topic.weight = 50;
    topics.push_back(topic);

    topic.id = IDPA;
    topic.weight = 50;
    topics.push_back(topic);

    topic.id = WR;
    topic.weight = 100;
    topics.push_back(topic);

    topic.id = NO_TOPIC;
    topic.weight = 0;
    topics.push_back(topic);

    setExams(exams);
    all_exams = exams;
}

void GradeCalculator::addExams(std::vector<Exam> exams)
{
    for(Exam ex : exams)
    {
        addExam(ex);
    }
}

void GradeCalculator::setExams(std::vector<Exam> exams)
{
    for(Topic &topic : topics)
    {
        topic.exams.clear();
    }
    for(Exam ex : exams)
    {
        addExam(ex);
    }
}

void GradeCalculator::addExam(Exam exam)
{
    for (Topic &topic : topics)
    {
        if(exam.topic_id == topic.id)
        {
            topic.exams.push_back(exam);
            return;
        }

    }
}

float GradeCalculator::getAvgTopicGrade(Topic top, int season)
{
    float sum = 0.0f;
    int count = 0;
    for(Exam exam : top.exams)
    {
        if (exam.confirmed && exam.season == season)
        {
            sum += exam.grade * (exam.weight / 100.0f);
            count += exam.weight / 100.0f;
        }
        
    }
    return sum / count;
}

float GradeCalculator::getGradeNeeded(Topic top, int season,float gradeWanted)
{
    float sum = 0.0f;
    int count = 0;
    for(Exam exam : top.exams)
    {
        if (exam.confirmed && exam.season == season)
        {
            sum += exam.grade * (exam.weight / 100.0f);
            count += exam.weight / 100.0f;
        }
    }
    if (count == 0)
        return 0.0f;
    count++;
    count *= gradeWanted;
    
    float result = count - sum;
    if(result < 1.0f)
        return 1.0f;
    else
        return count - sum;
}

GradeCalculator::~GradeCalculator()
{

}
