// Name: Đặng Tuấn Kiệt - Student ID: 25120085
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Set {
protected:
    vector<string> items;
public:
    virtual ~Set() = default;
    virtual bool add(const string& s) {
        if (find(items.begin(), items.end(), s) != items.end()) return false;
        items.push_back(s);
        return true;
    }
    virtual int addAll(const vector<string>& v) {
        int c = 0;
        for (auto& x : v) {
            if (add(x)) ++c;
        }
        return c;
    }
    size_t size() const { return items.size(); }
};

class CountingSet : public Set {
    int addCount = 0;
public:
    bool add(const string& s) override {
        ++addCount;
        return Set::add(s);
    }
    int addAll(const vector<string>& v) override {
        addCount += (int)v.size();
        return Set::addAll(v);
    }
    int getAddCount() const { return addCount; }
};

int main() {
    cout << "Name: Đặng Tuấn Kiệt | ID: 25120085\n";
    CountingSet s;
    s.addAll({"a", "b", "c"});
    cout << "Elements added   : 3\n";
    cout << "Expected count   : 3\n";
    cout << "Actual count     : " << s.getAddCount() << "\n";
    return 0;
}
