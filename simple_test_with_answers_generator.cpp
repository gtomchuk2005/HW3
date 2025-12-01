#include <iostream>
#include <fstream>
#include <memory>
#include "problem.h"

// ****************************************************************************
// Configuration details

// Title to be printed at the beginning of the test
std::string TITLE = "Arithmetic Test";

// Source file for problem bank
std::string BANK = "arithmetic_problems.tex";

// Filename for the created test
std::string FILENAME = "simple_test_with_answers.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 20; // The test must have 20 problems.
int MIN_TOPIC = 3; // Each topic must be covered 
int MAX_TOPIC = 7; // by 3-7 problems.
int MIN_DIFFICULTY = 65; // Total difficulty (using the difficulty defined 
int MAX_DIFFICULTY = 75; // in the problem bank) must be 65-75.

// tex files to include in the test file
std::string TEX_HEADER = "questions_tex_header.tex";
std::string CONTENT_HEADER = "simple_content_header.tex";

// ****************************************************************************

int main() {

    std::shared_ptr<ProblemReader> reader = std::make_shared<TopicDifficultyProblemReader>();
    
    //convert to problem objects
    std::vector<std::shared_ptr<Problem>> bank = reader->readProblems(BANK);

    // constraints
    std::vector<std::shared_ptr<ProblemConstraint>> constraints;
    constraints.push_back(std::make_shared<DifficultyConstraint>(MIN_DIFFICULTY, MAX_DIFFICULTY));
    constraints.push_back(std::make_shared<TopicCountConstraint>(MIN_TOPIC, MAX_TOPIC));

    // problem selector and select problems
    std::shared_ptr<ProblemSelector> selector = std::make_shared<ShuffleSelector>();
    std::vector<std::shared_ptr<Problem>> test = selector->selectProblems(bank, NUM_PROBLEMS, constraints);

    // Open the file to write the test to
    std::ofstream outputFile(FILENAME); 
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return 1;
    }

    // header writer and write header
    std::shared_ptr<HeaderWriter> headerWriter = 
        std::make_shared<SimpleHeaderWriter>(TEX_HEADER, CONTENT_HEADER, TITLE);
    headerWriter->writeHeader(outputFile);

    // problem formatter and write problems with answer key support
    std::shared_ptr<ProblemFormatter> formatter = std::make_shared<AnswerKeyProblemFormatter>();
    formatter->writeProblems(outputFile, test);

    // End the file
    outputFile << "\\end{enumerate}\n\\end{document}";
    outputFile.close();
}
