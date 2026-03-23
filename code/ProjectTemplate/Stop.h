#ifndef STOP_H
#define STOP_H

#include <string>

class Stop {
private:
    int order_{0};
    std::string note_;

public:
    int getOrder() const { return order_; }
    const std::string& getNote() const { return note_; }

    void setOrder(int o) { order_ = o; }
    void setNote(const std::string& n) { note_ = n; }
};

#endif // STOP_H
