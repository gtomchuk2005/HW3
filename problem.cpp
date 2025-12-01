#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <algorithm>
#include <random>
#include <map>
#include "problem.h"

// Split the string <s> at every occurence of the delimiter <del>.
static std::vector<std::string> split(std::string s, std::string del) {
    std::vector<std::string> v;
    int start = 0;
    for (int end = s.find(del, start); end != std::string::npos; end = s.find(del, start)) {
        v.push_back(s.substr(start, end - start));
        start = end + del.size();
    }
    v.push_back(s.substr(start));
    return v;
}

std::string FORMAT = "^([\\s\\S]*)\\\\answer\\{([\\s\\S]*)\\}[\\s\\S]*\\\\topic\\{(.*)\\}[\\s\\S]*\\\\difficulty\\{(.*)\\}";
std::regex re(FORMAT);

std::string TopicDifficultyProblem::getQuestion() {return question;}
std::string TopicDifficultyProblem::getAnswer() {return answer;}
std::string TopicDifficultyProblem::getTopic() {return topic;}
int TopicDifficultyProblem::getDifficulty() {return difficulty;}

TopicDifficultyProblem::TopicDifficultyProblem(std::string rawProblem) {
    std::smatch match;
    if (!std::regex_search(rawProblem, match, re) == true) {
        std::cerr << "Invalid problem: " << rawProblem;
        throw std::runtime_error("Invalid problem");
    }
    question = match.str(1);
    answer = match.str(2);
    topic = match.str(3);
    difficulty = std::stoi(match.str(4));
}

std::string TopicAuthorLengthProblem::getQuestion() {return question;}
std::string TopicAuthorLengthProblem::getAnswer() {return answer;}
std::string TopicAuthorLengthProblem::getTopic() {return topic;}
std::string TopicAuthorLengthProblem::getAuthor() {return author;}
bool TopicAuthorLengthProblem::isLong() {return longProblem;}

TopicAuthorLengthProblem::TopicAuthorLengthProblem(std::string rawProblem) {
    std::string FORMAT_TAL = "^([\\s\\S]*)\\\\answer\\{([\\s\\S]*)\\}[\\s\\S]*\\\\topic\\{(.*)\\}[\\s\\S]*\\\\author\\{(.*)\\}[\\s\\S]*\\\\isLong\\{(.*)\\}";
    std::regex re_tal(FORMAT_TAL);
    std::smatch match;
    if (!std::regex_search(rawProblem, match, re_tal) == true) {
        std::cerr << "Invalid problem: " << rawProblem;
        throw std::runtime_error("Invalid problem");
    }
    question = match.str(1);
    answer = match.str(2);
    topic = match.str(3);
    author = match.str(4);
    std::string isLongStr = match.str(5);
    longProblem = (isLongStr == "true");
}

std::vector<std::shared_ptr<Problem>> TopicDifficultyProblemReader::readProblems(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening the problem list" << std::endl;
        throw std::runtime_error("Cannot open problem list");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string str = buffer.str();

    std::vector<std::string> problemStrings = split(str, "\\item");
    problemStrings.erase(problemStrings.begin());

    std::vector<std::shared_ptr<Problem>> problems = {};
    for (std::string problemString : problemStrings) {
        auto problem = std::make_shared<TopicDifficultyProblem>(problemString);
        problems.push_back(problem);
    }
    return problems;
}

std::vector<std::shared_ptr<Problem>> TopicAuthorLengthProblemReader::readProblems(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening the problem list" << std::endl;
        throw std::runtime_error("Cannot open problem list");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string str = buffer.str();

    std::vector<std::string> problemStrings = split(str, "\\item");
    problemStrings.erase(problemStrings.begin());

    std::vector<std::shared_ptr<Problem>> problems = {};
    for (std::string problemString : problemStrings) {
        auto problem = std::make_shared<TopicAuthorLengthProblem>(problemString);
        problems.push_back(problem);
    }
    return problems;
}

DifficultyConstraint::DifficultyConstraint(int minDifficulty, int maxDifficulty)
    : minDifficulty(minDifficulty), maxDifficulty(maxDifficulty) {}

bool DifficultyConstraint::isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) {
    int totalDifficulty = 0;
    for (const auto& p : problems) {
        auto tdp = std::dynamic_pointer_cast<TopicDifficultyProblem>(p);
        if (tdp) {
            totalDifficulty += tdp->getDifficulty();
        }
    }
    return totalDifficulty >= minDifficulty && totalDifficulty <= maxDifficulty;
}

TopicCountConstraint::TopicCountConstraint(int minCount, int maxCount)
    : minCount(minCount), maxCount(maxCount) {}

bool TopicCountConstraint::isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) {
    std::map<std::string, int> topicCounts;
    for (const auto& p : problems) {
        auto tdp = std::dynamic_pointer_cast<TopicDifficultyProblem>(p);
        if (tdp) {
            topicCounts[tdp->getTopic()]++;
        }
    }
    
    for (const auto& [topic, count] : topicCounts) {
        if (count < minCount || count > maxCount) {
            return false;
        }
    }
    return true;
}

AuthorCountConstraint::AuthorCountConstraint(int minCount, int maxCount)
    : minCount(minCount), maxCount(maxCount) {}

bool AuthorCountConstraint::isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) {
    std::map<std::string, int> authorCounts;
    for (const auto& p : problems) {
        auto talp = std::dynamic_pointer_cast<TopicAuthorLengthProblem>(p);
        if (talp) {
            authorCounts[talp->getAuthor()]++;
        }
    }
    
    for (const auto& [author, count] : authorCounts) {
        if (count < minCount || count > maxCount) {
            return false;
        }
    }
    return true;
}

LongProblemConstraint::LongProblemConstraint(int minCount, int maxCount)
    : minCount(minCount), maxCount(maxCount) {}

bool LongProblemConstraint::isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) {
    int longCount = 0;
    for (const auto& p : problems) {
        auto talp = std::dynamic_pointer_cast<TopicAuthorLengthProblem>(p);
        if (talp && talp->isLong()) {
            longCount++;
        }
    }
    return longCount >= minCount && longCount <= maxCount;
}

std::vector<std::shared_ptr<Problem>> ShuffleSelector::selectProblems(
    const std::vector<std::shared_ptr<Problem>>& bank,
    int numProblems,
    const std::vector<std::shared_ptr<ProblemConstraint>>& constraints) {
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    std::vector<std::shared_ptr<Problem>> mutableBank = bank;
    
    while (true) {
        std::shuffle(mutableBank.begin(), mutableBank.end(), gen);
        std::vector<std::shared_ptr<Problem>> selected(
            mutableBank.begin(), 
            mutableBank.begin() + numProblems);
        
        bool allSatisfied = true;
        for (const auto& constraint : constraints) {
            if (!constraint->isSatisfied(selected)) {
                allSatisfied = false;
                break;
            }
        }
        
        if (allSatisfied) {
            return selected;
        }
    }
}

std::vector<std::shared_ptr<Problem>> SmartSelector::selectProblems(
    const std::vector<std::shared_ptr<Problem>>& bank,
    int numProblems,
    const std::vector<std::shared_ptr<ProblemConstraint>>& constraints) {
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    std::vector<std::shared_ptr<Problem>> mutableBank = bank;
    
    while (true) {
        std::shuffle(mutableBank.begin(), mutableBank.end(), gen);
        std::vector<std::shared_ptr<Problem>> selected;
        
        for (const auto& problem : mutableBank) {
            if (selected.size() >= numProblems) {
                break;
            }
            
            selected.push_back(problem);
            
            bool exceeded = false;
            for (const auto& constraint : constraints) {
                if (!constraint->isSatisfied(selected)) {
                    exceeded = true;
                    break;
                }
            }
            
            if (exceeded) {
                selected.pop_back();
            }
        }
        
        if (selected.size() == numProblems) {
            bool allSatisfied = true;
            for (const auto& constraint : constraints) {
                if (!constraint->isSatisfied(selected)) {
                    allSatisfied = false;
                    break;
                }
            }
            
            if (allSatisfied) {
                return selected;
            }
        }
    }
}

void SimpleProblemFormatter::writeProblems(std::ofstream& outputFile, 
                                          const std::vector<std::shared_ptr<Problem>>& problems) {
    for (const auto& problem : problems) {
        outputFile << "\\item " << problem->getQuestion() << "\n";
    }
}

void FancyProblemFormatter::writeProblems(std::ofstream& outputFile, 
                                         const std::vector<std::shared_ptr<Problem>>& problems) {
    int problem_number = 1;
    for (const auto& problem : problems) {
        if (problem_number % 2 == 1) {
            outputFile << "\\pagebreak\n\n";
        } else {
            outputFile << "\\vspace{350pt}\n\n";
        }
        outputFile << "\\item\\begin{tabular}[t]{p{5in} p{.3in} p{.8in}}\n";
        outputFile << problem->getQuestion();
        outputFile << "& & \\arabic{enumi}.\\hrulefill\n\\end{tabular}\n";
        problem_number += 1;
    }
}

void AnswerKeyProblemFormatter::writeProblems(std::ofstream& outputFile, 
                                              const std::vector<std::shared_ptr<Problem>>& problems) {
    for (const auto& problem : problems) {
        outputFile << "\\item \\question{" << problem->getQuestion() << "}\n";
        outputFile << "\\answer{" << problem->getAnswer() << "}\n";
    }
}

void LengthAwareProblemFormatter::writeProblems(std::ofstream& outputFile, 
                                                const std::vector<std::shared_ptr<Problem>>& problems) {
    std::vector<std::shared_ptr<Problem>> sortedProblems;
    std::vector<std::shared_ptr<Problem>> shortProblems;
    std::vector<std::shared_ptr<Problem>> longProblems;
    
    for (const auto& p : problems) {
        auto talp = std::dynamic_pointer_cast<TopicAuthorLengthProblem>(p);
        if (talp) {
            if (talp->isLong()) {
                longProblems.push_back(p);
            } else {
                shortProblems.push_back(p);
            }
        } else {
            shortProblems.push_back(p);
        }
    }
    
    sortedProblems.insert(sortedProblems.end(), shortProblems.begin(), shortProblems.end());
    sortedProblems.insert(sortedProblems.end(), longProblems.begin(), longProblems.end());
    
    int problem_number = 1;
    int short_count = shortProblems.size();
    
    for (const auto& problem : sortedProblems) {
        auto talp = std::dynamic_pointer_cast<TopicAuthorLengthProblem>(problem);
        bool isLongProblem = talp && talp->isLong();
        
        if (isLongProblem) {
            outputFile << "\\pagebreak\n\n";
        } else {
            if (problem_number % 2 == 1) {
                outputFile << "\\pagebreak\n\n";
            } else {
                outputFile << "\\vspace{350pt}\n\n";
            }
        }
        
        outputFile << "\\item\\begin{tabular}[t]{p{5in} p{.3in} p{.8in}}\n";
        outputFile << problem->getQuestion();
        outputFile << "& & \\arabic{enumi}.\\hrulefill\n\\end{tabular}\n";
        problem_number += 1;
    }
}

SimpleHeaderWriter::SimpleHeaderWriter(std::string texHeader, std::string contentHeader, std::string title)
    : texHeader(texHeader), contentHeader(contentHeader), title(title) {}

void SimpleHeaderWriter::writeHeader(std::ofstream& outputFile) {
    outputFile << "\\input{" << texHeader << "}\n";
    outputFile << "\\newcommand{\\testtitle}{" << title << "}\n";
    outputFile << "\\input{" << contentHeader << "}\n";
}

FancyHeaderWriter::FancyHeaderWriter(std::string texHeader, std::string contentHeader,
                                     std::string className, std::string term, std::string exam,
                                     std::string time, std::string title, std::string form,
                                     int numProblems)
    : texHeader(texHeader), contentHeader(contentHeader), className(className),
      term(term), exam(exam), time(time), title(title), form(form), numProblems(numProblems) {}

void FancyHeaderWriter::writeHeader(std::ofstream& outputFile) {
    outputFile << "\\input{" << texHeader << "}\n";
    outputFile << "\\newcommand{\\class}{" << className << "}\n";
    outputFile << "\\newcommand{\\term}{" << term << "}\n";
    outputFile << "\\newcommand{\\examno}{" << exam << "}\n";
    outputFile << "\\newcommand{\\dayeve}{" << time << "}\n";
    outputFile << "\\newcommand{\\formletter}{" << form << "}\n";
    outputFile << "\\newcommand{\\numproblems}{" << numProblems << " }\n";
    outputFile << "\\newcommand{\\testtitle}{" << title << "}\n";
    outputFile << "\\input{" << contentHeader << "}\n";
}