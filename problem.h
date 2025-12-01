#ifndef PROBLEM_H
#define PROBLEM_H

#include <string>
#include <vector>
#include <memory>
#include <fstream>

// ============================================================================
// PROBLEM CLASSES
// ============================================================================

// Base Problem interface - only assumes question and answer
class Problem {
public:
    virtual ~Problem() = default;
    virtual std::string getQuestion() = 0;
    virtual std::string getAnswer() = 0;
};

// Concrete implementation for problems with topic and difficulty
class TopicDifficultyProblem : public Problem {
public:
    std::string getQuestion() override;
    std::string getAnswer() override;
    std::string getTopic();
    int getDifficulty();
    TopicDifficultyProblem(std::string rawProblem);
private:
    std::string question;
    std::string answer;
    std::string topic;
    int difficulty;
};

class TopicAuthorLengthProblem : public Problem {
public:
    std::string getQuestion() override;
    std::string getAnswer() override;
    std::string getTopic();
    std::string getAuthor();
    bool isLong();
    TopicAuthorLengthProblem(std::string rawProblem);
private:
    std::string question;
    std::string answer;
    std::string topic;
    std::string author;
    bool longProblem;
};

class ProblemReader {
public:
    virtual ~ProblemReader() = default;
    virtual std::vector<std::shared_ptr<Problem>> readProblems(std::string filename) = 0;
};

class TopicDifficultyProblemReader : public ProblemReader {
public:
    std::vector<std::shared_ptr<Problem>> readProblems(std::string filename) override;
};

class TopicAuthorLengthProblemReader : public ProblemReader {
public:
    std::vector<std::shared_ptr<Problem>> readProblems(std::string filename) override;
};

class ProblemConstraint {
public:
    virtual ~ProblemConstraint() = default;
    virtual bool isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) = 0;
};

class DifficultyConstraint : public ProblemConstraint {
public:
    DifficultyConstraint(int minDifficulty, int maxDifficulty);
    bool isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) override;
private:
    int minDifficulty;
    int maxDifficulty;
};

class TopicCountConstraint : public ProblemConstraint {
public:
    TopicCountConstraint(int minCount, int maxCount);
    bool isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) override;
private:
    int minCount;
    int maxCount;
};

class AuthorCountConstraint : public ProblemConstraint {
public:
    AuthorCountConstraint(int minCount, int maxCount);
    bool isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) override;
private:
    int minCount;
    int maxCount;
};

class LongProblemConstraint : public ProblemConstraint {
public:
    LongProblemConstraint(int minCount, int maxCount);
    bool isSatisfied(const std::vector<std::shared_ptr<Problem>>& problems) override;
private:
    int minCount;
    int maxCount;
};

class ProblemSelector {
public:
    virtual ~ProblemSelector() = default;
    virtual std::vector<std::shared_ptr<Problem>> selectProblems(
        const std::vector<std::shared_ptr<Problem>>& bank,
        int numProblems,
        const std::vector<std::shared_ptr<ProblemConstraint>>& constraints) = 0;
};

class ShuffleSelector : public ProblemSelector {
public:
    std::vector<std::shared_ptr<Problem>> selectProblems(
        const std::vector<std::shared_ptr<Problem>>& bank,
        int numProblems,
        const std::vector<std::shared_ptr<ProblemConstraint>>& constraints) override;
};

class SmartSelector : public ProblemSelector {
public:
    std::vector<std::shared_ptr<Problem>> selectProblems(
        const std::vector<std::shared_ptr<Problem>>& bank,
        int numProblems,
        const std::vector<std::shared_ptr<ProblemConstraint>>& constraints) override;
};

class ProblemFormatter {
public:
    virtual ~ProblemFormatter() = default;
    virtual void writeProblems(std::ofstream& outputFile, const std::vector<std::shared_ptr<Problem>>& problems) = 0;
};

class SimpleProblemFormatter : public ProblemFormatter {
public:
    void writeProblems(std::ofstream& outputFile, const std::vector<std::shared_ptr<Problem>>& problems) override;
};

class FancyProblemFormatter : public ProblemFormatter {
public:
    void writeProblems(std::ofstream& outputFile,  const std::vector<std::shared_ptr<Problem>>& problems) override;
};

class AnswerKeyProblemFormatter : public ProblemFormatter {
public:
    void writeProblems(std::ofstream& outputFile, const std::vector<std::shared_ptr<Problem>>& problems) override;
};

class LengthAwareProblemFormatter : public ProblemFormatter {
public:
    void writeProblems(std::ofstream& outputFile, const std::vector<std::shared_ptr<Problem>>& problems) override;
};

class HeaderWriter {
public:
    virtual ~HeaderWriter() = default;
    virtual void writeHeader(std::ofstream& outputFile) = 0;
};

class SimpleHeaderWriter : public HeaderWriter {
public:
    SimpleHeaderWriter(std::string texHeader, std::string contentHeader, std::string title);
    void writeHeader(std::ofstream& outputFile) override;
private:
    std::string texHeader;
    std::string contentHeader;
    std::string title;
};

class FancyHeaderWriter : public HeaderWriter {
public:
    FancyHeaderWriter(std::string texHeader, std::string contentHeader,
                      std::string className, std::string term, std::string exam,
                      std::string time, std::string title, std::string form,
                      int numProblems);
    void writeHeader(std::ofstream& outputFile) override;
private:
    std::string texHeader;
    std::string contentHeader;
    std::string className;
    std::string term;
    std::string exam;
    std::string time;
    std::string title;
    std::string form;
    int numProblems;
};

#endif