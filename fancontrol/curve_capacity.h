#pragma once

// Reserve one array element for the end marker.
class CurveCapacity {
public:
    explicit CurveCapacity(int capacity) : capacity_(capacity), count_(0), overflowed_(false) {}
    bool accept() {
        if (count_ >= capacity_ - 1) { overflowed_ = true; return false; }
        ++count_;
        return true;
    }
    int count() const { return count_; }
    bool overflowed() const { return overflowed_; }
private:
    int capacity_;
    int count_;
    bool overflowed_;
};
