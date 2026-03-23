#ifndef REPORT_H
#define REPORT_H

#include <string>

class Report {
private:
    std::string date_;
    std::string details_;
    std::string status_{"open"};
    std::string mediaPath_;

public:
    void attachMedia(std::string path);
    void close();

    const std::string& getDate()   const { return date_; }
    const std::string& getDetails()const { return details_; }
    const std::string& getStatus() const { return status_; }
    const std::string& getMedia()  const { return mediaPath_; }
};

#endif // REPORT_H
