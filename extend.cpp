#include <iostream>
#include <vector>
#include <string>
using namespace std;

class StudySession {
public:
    int id;
    string name;
    int hour;
    bool finished;
    double fee;
    StudySession(int i, string n, int h) : id(i), name(n), hour(h), finished(false), fee(0) {}
    void finish() { fee = hour * 2.5; finished = true; }
    void show() const {
        cout << id << " " << name << " " << hour << "h " << fee << endl;
    }
};

int main() {
    vector<StudySession> vec;
    vec.emplace_back(1, "A", 1);
    vec.emplace_back(2, "B", 2);
    vec.emplace_back(3, "C", 3);

    // push_back 新增第4条
    vec.push_back(StudySession(4, "D", 4));

    cout << "全部记录：\n";
    for (auto &s : vec) s.show();

    // 查找
    for (auto &s : vec) {
        if (s.id == 4) {
            cout << "\n第4条元素地址：" << &s << endl;
        }
    }
    return 0;
}
