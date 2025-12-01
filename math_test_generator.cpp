#include <iostream>
#include <fstream>
#include <memory>
#include "problem.h"

// ****************************************************************************
// Configuration details

// Variable information to be printed on the test
std::string CLASS = "Math";
std::string TERM = "Fall 2025";
std::string EXAM = "925";
std::string TIME = "Day";
std::string TITLE = "Final Exam";
std::string FORM = "A";

// Source file for problem bank
std::string BANK = "math_problems.tex";

// Filename for the created test
std::string FILENAME = "math_test.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 10; // The test must have 10 problems.
int MIN_AUTHOR = 1; // Each author must contribute
int MAX_AUTHOR = 2; // 1-2 problems.
int MIN_TOPIC = 1; // Each topic must be covered
int MAX_TOPIC = 2; // by 1-2 problems.
int MIN_LONG = 3; // Must have 3-4 long problems
int MAX_LONG = 4; // (randomly determined each run)

// tex files to include in the test file
std::string TEX_HEADER = "fancy_tex_header.tex";
std::string CONTENT_HEADER = "fancy_content_header.tex";

// ****************************************************************************

int main() {
    // problem reader
    std::shared_ptr<ProblemReader> reader = std::make_shared<TopicAuthorLengthProblemReader>();
    
    // convert to problem objects
    std::vector<std::shared_ptr<Problem>> bank = reader->readProblems(BANK);

    // constraints
    std::vector<std::shared_ptr<ProblemConstraint>> constraints;
    constraints.push_back(std::make_shared<AuthorCountConstraint>(MIN_AUTHOR, MAX_AUTHOR));
    constraints.push_back(std::make_shared<TopicCountConstraint>(MIN_TOPIC, MAX_TOPIC));
    constraints.push_back(std::make_shared<LongProblemConstraint>(MIN_LONG, MAX_LONG));

    // Use smart selector (faster algorithm)
    std::shared_ptr<ProblemSelector> selector = std::make_shared<SmartSelector>();
    std::vector<std::shared_ptr<Problem>> test = selector->selectProblems(bank, NUM_PROBLEMS, constraints);

    // Open the file to write the test to
    std::ofstream outputFile(FILENAME); 
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return 1;
    }

    // header writer and write header
    std::shared_ptr<HeaderWriter> headerWriter = 
        std::make_shared<FancyHeaderWriter>(TEX_HEADER, CONTENT_HEADER, CLASS, TERM, 
                                           EXAM, TIME, TITLE, FORM, NUM_PROBLEMS);
    headerWriter->writeHeader(outputFile);

    // Use length-aware formatter that sorts and spaces problems appropriately
    std::shared_ptr<ProblemFormatter> formatter = std::make_shared<LengthAwareProblemFormatter>();
    formatter->writeProblems(outputFile, test);

    // End the file
    outputFile << "\\end{enumerate}\n\\end{document}";
    outputFile.close();
}
