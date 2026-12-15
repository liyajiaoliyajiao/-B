// 自习室计费单 - 第六章扩展
// 编译: g++ -std=c++17 main.cpp -o study
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ===================== Time =====================
class Time {
private:
    int h, m;
public:
    Time() : h(0), m(0) {}
    Time(int hh, int mm) : h(hh), m(mm) {}
    int getHour() const { return h; }
    int getMinute() const { return m; }
    int toMinutes() const { return h * 60 + m; }
    bool operator>(const Time& o) const { return toMinutes() > o.toMinutes(); }
    void show() const {
        cout << setfill('0') << setw(2) << h << ":"
            << setw(2) << m << setfill(' ');
    }
};

// ===================== StudySession =====================
class StudySession {
private:
    int id;
    string name;
    string seatType;     // "Standard" / "Quiet"
    Time start, end;
    bool finished;
    int duration;
    int fee;
public:
    StudySession(int id_, string name_, string seat_, Time st)
        : id(id_), name(name_), seatType(seat_), start(st),
        finished(false), duration(0), fee(0) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    void setName(const string& n) { name = n; }
    bool isFinished() const { return finished; }
    int durationMinutes() const { return duration; }
    int feeYuan() const { return fee; }

    // 首次且 end > start 才结算
    bool finish(Time e) {
        if (finished) return false;
        if (!(e > start)) return false;
        end = e;
        finished = true;
        duration = e.toMinutes() - start.toMinutes();
        int seg = (duration + 29) / 30;          // 向上取整段数
        int unit = (seatType == "Quiet") ? 3 : 2;
        fee = seg * unit;
        return true;
    }

    void show() const {
        cout << "编号:" << id << " 姓名:" << name
            << " 座位:" << seatType << " 开始:";
        start.show();
        if (finished) {
            cout << " 结束:"; end.show();
            cout << " 时长:" << duration << "分钟 费用:" << fee << "元";
        }
        else {
            cout << " [使用中] 时长:0分钟 费用:0元";
        }
        cout << "\n";
    }
};

// ===================== 三个数组函数 =====================
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i)
        if (a[i].getId() == id) return &a[i];
    return nullptr;
}
int countFinished(const StudySession* a, int n) {
    int c = 0;
    for (int i = 0; i < n; ++i)
        if (a[i].isFinished()) ++c;
    return c;
}
int totalFee(const StudySession* a, int n) {
    int s = 0;
    for (int i = 0; i < n; ++i) s += a[i].feeYuan();
    return s;
}

// ===================== 测试 =====================
int main() {
    cout << "===== 测试1: Time =====\n";
    Time t0, t1(8, 10);
    t0.show(); cout << " / " << t0.toMinutes() << "分钟\n";
    t1.show(); cout << " / " << t1.toMinutes() << "分钟\n";

    cout << "\n===== 测试2: 新记录未结束 =====\n";
    StudySession s2(101, "张同学", "Standard", Time(8, 10));
    cout << "isFinished=" << (s2.isFinished() ? "true" : "false")
        << " 时长=" << s2.durationMinutes()
        << " 费用=" << s2.feeYuan() << "\n";

    cout << "\n===== 测试3: 标准55分 / 安静91分 =====\n";
    {
        StudySession a(1, "A", "Standard", Time(8, 10));
        a.finish(Time(9, 5));
        StudySession b(2, "B", "Quiet", Time(9, 0));
        b.finish(Time(10, 31));
        cout << "标准55分费用=" << a.feeYuan() << "元\n";
        cout << "安静91分费用=" << b.feeYuan() << "元\n";
    }

    cout << "\n===== 测试4: 标准30分 / 31分 =====\n";
    {
        StudySession a(1, "A", "Standard", Time(8, 0));
        a.finish(Time(8, 30));
        StudySession b(2, "B", "Standard", Time(8, 0));
        b.finish(Time(8, 31));
        cout << "30分费用=" << a.feeYuan() << "元\n";
        cout << "31分费用=" << b.feeYuan() << "元\n";
    }

    cout << "\n===== 测试5: 非法结束再合法 =====\n";
    {
        StudySession a(1, "A", "Standard", Time(9, 0));
        cout << "等于开始: " << (a.finish(Time(9, 0)) ? "true" : "false") << "\n";
        cout << "早于开始: " << (a.finish(Time(8, 0)) ? "true" : "false") << "\n";
        cout << "合法结束: " << (a.finish(Time(9, 30)) ? "true" : "false") << "\n";
    }

    cout << "\n===== 测试6: 重复结束 =====\n";
    {
        StudySession a(1, "A", "Standard", Time(8, 0));
        a.finish(Time(8, 30));
        int f1 = a.feeYuan();
        bool r = a.finish(Time(9, 0));
        cout << "再次结束返回=" << (r ? "true" : "false")
            << " 费用保持=" << a.feeYuan() << " (原" << f1 << ")\n";
    }

    // ===== 规定演示数据 =====
    cout << "\n===== 规定演示数据 =====\n";
    StudySession records[3] = {
        StudySession(101, "张同学",   "Standard", Time(8, 10)),
        StudySession(202, "李同学",   "Quiet",    Time(9, 0)),
        StudySession(303, "Chen Ming","Standard", Time(10, 0))
    };
    int n = 3;
    records[0].finish(Time(9, 5));
    records[1].finish(Time(10, 31));

    cout << "\n===== 测试7: 查找首/末/缺失 =====\n";
    {
        StudySession* p1 = findById(records, n, 101);
        StudySession* p3 = findById(records, n, 303);
        StudySession* p9 = findById(records, n, 999);
        cout << "101:" << (p1 ? "找到" : "nullptr") << "\n";
        cout << "303:" << (p3 ? "找到" : "nullptr") << "\n";
        cout << "999:" << (p9 ? "找到" : "nullptr") << "\n";
    }

    cout << "\n===== 测试8: 通过101指针结算 =====\n";
    {
        // 先还原101为未结束，演示指针结算
        StudySession demo[3] = {
            StudySession(101, "张同学",   "Standard", Time(8, 10)),
            StudySession(202, "李同学",   "Quiet",    Time(9, 0)),
            StudySession(303, "Chen Ming","Standard", Time(10, 0))
        };
        StudySession* p = findById(demo, 3, 101);
        if (p) p->finish(Time(9, 5));
        cout << "records[0]已结束=" << (demo[0].isFinished() ? "true" : "false") << "\n";
        cout << "records[1]已结束=" << (demo[1].isFinished() ? "true" : "false") << "\n";
        cout << "records[2]已结束=" << (demo[2].isFinished() ? "true" : "false") << "\n";
    }

    cout << "\n===== 测试9: 汇总 =====\n";
    cout << "已结束=" << countFinished(records, n)
        << " 总费用=" << totalFee(records, n) << "元\n";
    cout << "n=0: 已结束=" << countFinished(records, 0)
        << " 总费用=" << totalFee(records, 0) << "元\n";

    cout << "\n===== 测试10: backup复制 =====\n";
    {
        StudySession backup = records[0];   // 值复制
        records[0].finish(Time(9, 0));      // 已结束，此调用无效
        backup.finish(Time(8, 40));         // backup 30分钟
        cout << "原记录费用=" << records[0].feeYuan() << "元\n";
        cout << "backup费用=" << backup.feeYuan() << "元\n";
        cout << "backup不加入数组汇总，汇总仍=" << totalFee(records, n) << "元\n";
    }

    cout << "\n===== 测试11: 姓名空格 =====\n";
    {
        StudySession s(303, "temp", "Standard", Time(10, 0));
        s.setName("Chen Ming");
        cout << "读取姓名:" << s.getName() << "\n";
        s.show();
    }

    cout << "\n===== 显示全部记录 =====\n";
    for (int i = 0; i < n; ++i) records[i].show();

    return 0;
}