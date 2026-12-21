#ifndef bigdashcolor_hpp
#define bigdashcolor_hpp

#include <iostream>
class BigDashColor {
public:
    static void green(std::ostream& output);
    static void red(std::ostream& output);
    static void blue(std::ostream& output);
    static void reset(std::ostream& output);
};
#endif
