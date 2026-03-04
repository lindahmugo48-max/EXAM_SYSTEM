#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
using namespace std;

class Exam {
protected:
    string examID;
    string subject;
    int duration;
public:
    Exam(const string& id, const string& sub, int dur) : examID(id), subject(sub), duration(dur) {
        if (dur <= 0) throw invalid_argument("Duration must be positive");
    }
    virtual ~Exam() {}
    virtual double gradeExam() const = 0;
};

class MultipleChoiceExam : public Exam {
    int totalQuestions;
    int correctAnswers;
public:
    MultipleChoiceExam(const string& id, const string& sub, int dur, int tq, int ca)
        : Exam(id, sub, dur), totalQuestions(tq), correctAnswers(ca) {
        if (tq <= 0) throw invalid_argument("Total questions must be > 0");
        if (ca < 0 || ca > tq) throw invalid_argument("Correct answers out of range");
    }
    double gradeExam() const { return (100.0 * correctAnswers) / totalQuestions; }
};

class EssayExam : public Exam {
    string topic;
    double contentScore;
    double structureScore;
    double grammarScore;
public:
    EssayExam(const string& id, const string& sub, int dur, const string& tp,
              double content, double structure, double grammar)
        : Exam(id, sub, dur), topic(tp), contentScore(content), structureScore(structure), grammarScore(grammar) {
        if (content < 0 || content > 100 || structure < 0 || structure > 100 || grammar < 0 || grammar > 100)
            throw invalid_argument("Essay component score must be 0..100");
    }
    double gradeExam() const {
        return contentScore * 0.5 + structureScore * 0.3 + grammarScore * 0.2;
    }
};

int main() {
    cout << fixed << setprecision(2);
    try {
        cout << "Question 2 Alternative #2\n";

        MultipleChoiceExam mc("M202", "Networks", 60, 40, 31);
        EssayExam essay("E301", "Software Testing", 120, "Exception Handling", 82, 76, 88);

        cout << "MC Grade: " << mc.gradeExam() << "%\n";
        cout << "Essay Grade: " << essay.gradeExam() << "%\n";
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
    }
    return 0;
}
