#include "Report.h"

#include <iomanip>
#include <sstream>

// Totals the marks and counts grades: A 85+, B 70+, C 50+, D below 50.
Report buildReport(const std::vector<Student>& students) {
    Report r;
    double total = 0;
    for (std::size_t i = 0; i < students.size(); ++i) {
        const double m = students[i].getMarks();
        total += m;
        if (m > students[r.highest].getMarks()) r.highest = i;
        if (m < students[r.lowest].getMarks()) r.lowest = i;
        if (m >= 85) ++r.gradeA;
        else if (m >= 70) ++r.gradeB;
        else if (m >= 50) ++r.gradeC;
        else ++r.gradeD;
    }
    r.average = total / static_cast<double>(students.size());
    return r;
}

// Builds the text shown on screen and saved to report.txt.
std::string formatReport(const std::vector<Student>& students) {
    if (students.empty()) return "No students to report.\n";
    const Report r = buildReport(students);
    const Student& top = students[r.highest];
    const Student& low = students[r.lowest];

    std::ostringstream out;
    out << std::fixed << std::setprecision(2)
        << "===== CLASS REPORT =====\n"
        << "Students : " << students.size() << '\n'
        << "Average  : " << r.average << '\n'
        << "Highest  : " << top.getName() << " (" << top.getMarks() << ")\n"
        << "Lowest   : " << low.getName() << " (" << low.getMarks() << ")\n"
        << "Grades   : A=" << r.gradeA << "  B=" << r.gradeB
        << "  C=" << r.gradeC << "  D=" << r.gradeD << '\n';
    return out.str();
}
