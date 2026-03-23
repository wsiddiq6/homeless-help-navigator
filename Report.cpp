#include "Report.h"

void Report::attachMedia(std::string path) { mediaPath_ = std::move(path); }
void Report::close() { status_ = "closed"; }
