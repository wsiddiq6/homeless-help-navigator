#ifndef STOP_H
#define STOP_H

#include <string>

class Stop {
private:
    int order_{0};
    int hotspotId_{0};
    std::string note_;

public:
    int getOrder() const { return order_; }
    int getHotspotId() const { return hotspotId_; }
    const std::string& getNote() const { return note_; }

    void setOrder(int o) { order_ = o; }
    void setHotspotId(int id) { hotspotId_ = id; }
    void setNote(const std::string& n) { note_ = n; }
};

#endif // STOP_H
