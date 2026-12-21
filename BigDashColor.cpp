#include "BigDashColor.hpp"

void BigDashColor::green(std::ostream& output) {
    output << "\033[32m";
}
void BigDashColor::red(std::ostream& output) {
    output << "\033[31m";
}
void BigDashColor::blue(std::ostream& output) {
    output << "\033[34m";
}
void BigDashColor::reset(std::ostream& output) {
    output << "\033[0m";
}
