// Name: Đặng Tuấn Kiệt - Student ID: 25120085
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class ISet {
public:
    virtual ~ISet() = default;
    virtual bool add(const string& s) = 0;
    virtual int addAll(const vector<string>& v) = 0;
    virtual size_t size() const = 0;
};

class SimpleSet : public ISet {
    vector<string> items;
public:
    bool add(const string& s) override {
        if (find(items.begin(), items.end(), s) != items.end()) return false;
        items.push_back(s);
        return true;
    }
    int addAll(const vector<string>& v) override {
        int c = 0;
        for (auto& x : v) {
            if (add(x)) ++c;
        }
        return c;
    }
    size_t size() const override { return items.size(); }
};

class CountingSet : public ISet {
    unique_ptr<ISet> inner;
    int addCount = 0;
public:
    explicit CountingSet(unique_ptr<ISet> s) : inner(move(s)) {}
    bool add(const string& s) override {
        ++addCount;
        return inner->add(s);
    }
    int addAll(const vector<string>& v) override {
        addCount += (int)v.size();
        return inner->addAll(v);
    }
    size_t size() const override { return inner->size(); }
    int getAddCount() const { return addCount; }
};

int main() {
    cout << "Name: Đặng Tuấn Kiệt | ID: 25120085\n";
    CountingSet s(make_unique<SimpleSet>());
    s.addAll({"a", "b", "c"});
    cout << "Elements added   : 3\n";
    cout << "Expected count   : 3\n";
    cout << "Actual count     : " << s.getAddCount() << "\n";
    return 0;
}
