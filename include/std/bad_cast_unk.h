#ifndef STD_BAD_CAST_UNK_H
#define STD_BAD_CAST_UNK_H

#include <typeinfo>

namespace std {

// inferred: MSL <typeinfo>; std::bad_cast derives from std::exception
class bad_cast : public exception {
public:
    virtual ~bad_cast() {}
    virtual const char* what() const { return "bad_cast"; }
};
} // namespace std

#endif
