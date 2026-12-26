#ifndef GAME_LEXICAL_CAST_UNK_H
#define GAME_LEXICAL_CAST_UNK_H

// Partial reconstruction of boost/lexical_cast.hpp (Boost 1.34) as inlined in game/GameEventScript (0x80393BEC). File name invented.

#include "std/bad_cast_unk.h"
#include "std/istream.h"

namespace boost {

// inferred: Boost 1.34 lexical_cast.hpp (the source and target type_info pointers at 0x04/0x08,
// 0x80393F64)
class bad_lexical_cast : public std::bad_cast {
public:
    bad_lexical_cast(const std::type_info& source_type_arg, const std::type_info& target_type_arg)
        : source(&source_type_arg), target(&target_type_arg) {}
    virtual ~bad_lexical_cast() {}
    virtual const char* what() const {
        return "bad lexical cast: source type value could not be interpreted as target";
    }

private:
    const std::type_info* source;
    const std::type_info* target;
};

// inferred: the game is built with BOOST_NO_EXCEPTIONS (defined in atn/Util_unk.cpp)
void throw_exception(const std::exception& e);

namespace detail {

// inferred: character of the stream of a type (Boost 1.34)
template <typename Type>
struct stream_char {
    typedef char type;
};

// inferred: Boost 1.34 lexical_stream on a std::stringstream; the precision is
// numeric_limits<int>::digits10 + 1 (stored 10, 0x80393E94)
template <typename Target, typename Source>
class lexical_stream {
public:
    lexical_stream() {
        stream.unsetf(std::ios_base::skipws);
        stream.precision(10);
    }
    bool operator<<(const Source& input) { return !(stream << input).fail(); }
    bool operator>>(std::string& output) {
        output = stream.str();
        return true;
    }

private:
    typedef typename stream_char<Target>::type char_type;
    std::basic_stringstream<char_type> stream;
};

} // namespace detail

// inferred: weak copy 0x80393BEC (boost::lexical_cast<std::string>(const int&))
template <typename Target, typename Source>
inline Target lexical_cast(const Source& arg) {
    detail::lexical_stream<Target, Source> interpreter;
    Target result;
    if (!(interpreter << arg && interpreter >> result)) {
        throw_exception(bad_lexical_cast(typeid(Source), typeid(Target)));
    }
    return result;
}
} // namespace boost

#endif
