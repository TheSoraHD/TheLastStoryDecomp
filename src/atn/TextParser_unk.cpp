// atn/TextParser_unk.cpp (file name invented): reader of the tagged text files (TextParser_unk, 0x800E0CF0-0x800E19AC)
// and the weak MSL iostream code around it (std::basic_stringbuf<char>, std::basic_ostream<char> and its sentry, the
// iostream __sinit), 0x800E0A64-0x800E2A24. Its string pool (lbl_80735164) starts with the strings of an XML writer
// that the linker removed. The weak copies are explicit instantiations here, in the order of the DOL.
#include "std/string.h"
#include "std/vector.h"
#include "std/string_members.h"
#include "std/ostream.h"
#include "std/sstream.h"
#include "std/istream.h"
#include "std/ios_init.h"
#include "std/ostream_sentry_unk.h"
#include "std/locale_facet_dtor_unk.h"
#include "std/locale_late_unk.h"
#include "atn/TextParser_unk.h"

namespace std {

// inferred: not inline (the vtable of basic_ostream, 0x80779AA0, comes after the ones of basic_stringbuf and basic_streambuf)
template <class C, class T>
basic_ostream<C, T>::basic_ostream(basic_streambuf<C, T>* sb) {
    this->init(sb);
}

// inferred: MSL <sstream> output string stream (only used by the function that the linker removed)
template <class C, class T = char_traits<C>, class A = allocator<C> >
class basic_ostringstream : public basic_ostream<C, T> {
public:
    basic_ostringstream() : basic_ostream<C, T>(&mBuf), mBuf(ios_base::out) {}
    virtual ~basic_ostringstream() {}

    basic_stringbuf<C, T, A> mBuf;
};

template <class C, class T, class A>
basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const basic_string<C, T, A>& s) {
    typename basic_ostream<C, T>::sentry ok(os);
    if (ok.mOk) {
        if (os.rdbuf()->sputn(s.data(), s.size()) != (streamsize)s.size()) {
            os.setstate(ios_base::failbit);
        }
    }
    return os;
}

} // namespace std

// inferred: XML writer that the linker removed (its strings start the pool of the unit, lbl_80735164; it uses the first copy of
// the unit, setstate 0x800E0A64)
void WriteXmlText_unk(std::basic_ostream<char>& os, const std::string& s, const char** out) {
    out[0] = "&lt;";
    out[1] = "&gt;";
    out[2] = "=\"";
    out[3] = "\"";
    out[4] = "\t";
    out[5] = "<!--";
    out[6] = "-->";
    out[7] = "";
    out[8] = "/>";
    out[9] = "</";
    out[10] = "vector length error";
    out[11] = "basic_string::reserve length_error";
    os << s;
}

extern "C" {

// inferred: accessors of a small container used by game/Em203GreaterDaemon (class unknown, names
// invented; the word at +4 is a count)
struct Count4_unk {
    void* m00;
    int m04;
};

int fn_800E0AA8(const Count4_unk* c) {
    return c->m04;
}

bool fn_800E0AB0(const Count4_unk* c) {
    return c->m04 == 0;
}

} // extern "C"

// inferred: the function of the same writer with a string stream, also removed: asks for the destructors 0x800E0AC0-0x800E0C8C
// and for the vtables 0x807799C0-0x80779AA0
unsigned long WriteXml_unk(const std::string& s, const char** out) {
    std::basic_ostringstream<char> os;
    WriteXmlText_unk(os, s, out);
    return os.mBuf.mStr.size();
}

namespace std {

template <class C, class T>
int basic_streambuf<C, T>::sync() {
    return 0;
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::overflow(int_type) {
    return -1;
}

inline ios_base::openmode __or_unk(ios_base::openmode a, ios_base::openmode b) {
    return ios_base::openmode(int(a) | int(b));
}
inline ios_base::openmode __and_unk(ios_base::openmode a, ios_base::openmode b) {
    return ios_base::openmode(int(a) & int(b));
}
// inferred: basic_streambuf::setg and setp as inlined here (the stores of the pointers that do not change are
// removed, but their loads take registers: r5 at 0x800E1DB0, r8 and r6 in seekpos)
template <class C, class T>
inline void __setg_unk(basic_streambuf<C, T>* s, C* b, C* n, C* e) {
    s->mEback = b;
    s->mGptr = n;
    s->mEgptr = e;
}
template <class C, class T>
inline void __setp_unk(basic_streambuf<C, T>* s, C* b, C* e) {
    s->mPbase = b;
    s->mPptr = b;
    s->mEpptr = e;
}
template <class C, class T, class A>
typename basic_stringbuf<C, T, A>::int_type basic_stringbuf<C, T, A>::underflow() {
    if (this->mGptr == 0) {
        return -1;
    }
    if (mHigh < this->mPptr) {
        mHigh = this->mPptr;
    }
    C* end = mHigh;
    if (this->mEgptr < end) {
        __setg_unk<C, T>(this, this->mEback, this->mGptr, end);
    }
    if (this->mGptr < this->mEgptr) {
        return (unsigned char)*this->mGptr;
    }
    return -1;
}

// inferred: putback one character, accepting a different character only in output mode
// inferred: the end of file is put back as not_eof(c) (MSL; the original computes it, 0x800E1DE4)
// inferred: C-style locals, the get pointer read once (registers of the original)
template <class C, class T, class A>
typename basic_stringbuf<C, T, A>::int_type basic_stringbuf<C, T, A>::pbackfail(int_type c) {
    C ch;
    C* g;
    g = this->mGptr;
    if (this->mEback >= g) {
        return -1;
    }
    if (c == -1) {
        this->mGptr = g - 1;
        return c == -1 ? 0 : c;
    }
    ch = (C)c;
    if ((mMode & ios_base::out) == 0 && ch != g[-1]) {
        return -1;
    }
    this->mGptr--;
    *this->mGptr = ch;
    return c;
}

template <class C, class T, class A>
typename basic_stringbuf<C, T, A>::int_type basic_stringbuf<C, T, A>::overflow(int_type c) {
    if ((mMode & ios_base::out) == 0) {
        return -1;
    }
    if (c == -1) {
        return 0;
    }
    if (this->mPptr < this->mEpptr) {
        *this->mPptr = (C)c;
        this->mPptr++;
        if (mHigh < this->mPptr) {
            mHigh = this->mPptr;
        }
        if ((mMode & ios_base::in) != 0 && this->mEgptr < mHigh) {
            __setg_unk<C, T>(this, this->mEback, this->mGptr, mHigh);
        }
        return c;
    }

    int putOffset = (int)(this->mPptr - this->mPbase);
    int getOffset = (int)(this->mGptr - this->mEback);
    int newPutOffset = putOffset + 1;
    int highOffset = (int)(mHigh - this->mPbase);
    if (highOffset < newPutOffset) {
        highOffset = newPutOffset;
    }
    C ch = (C)c;
    mStr.replace(mStr.size(), 0, &ch, &ch + 1);
    unsigned int capacity = (unsigned int)mStr.capacity() - 1;
    unsigned int size = (unsigned int)mStr.size();
    if (capacity > size) {
        mStr.replace(size, 0, capacity - size, (C)0);
    } else {
        mStr.replace(capacity, size - capacity, 0, (C)0);
    }
    C* data = (C*)mStr.data();
    if ((mMode & ios_base::in) != 0) {
        this->mEback = data;
        this->mGptr = data + getOffset;
        this->mEgptr = data + highOffset;
    }
    C* end = data + mStr.size();
    this->mPbase = data;
    this->mEpptr = end;
    this->mPptr = data + newPutOffset;
    mHigh = data + highOffset;
    return c;
}

// inferred: seekoff/seekpos return an 8-byte streamoff plus a 4-byte conversion state
template <class C, class T, class A>
typename basic_stringbuf<C, T, A>::pos_type basic_stringbuf<C, T, A>::seekoff(off_type off, ios_base::seekdir way,
                                                                           ios_base::openmode which) {
    ios_base::openmode mode = __and_unk(which, __or_unk(ios_base::in, ios_base::out));
    ios_base::openmode both = __or_unk(ios_base::in, ios_base::out);
    if (((unsigned int)both == (unsigned int)mode && (unsigned int)way == (unsigned int)ios_base::cur) || mode == 0) {
        return pos_type(-1);
    }
    int input = which & ios_base::in;
    int output;
    if ((input && (mMode & ios_base::in) == 0) || ((output = (which & ios_base::out)) && (mMode & ios_base::out) == 0)) {
        return pos_type(-1);
    }
    if ((input && this->mGptr == 0) || (output && this->mPptr == 0)) {
        return pos_type(-1);
    }
    if (mHigh < this->mPptr) {
        mHigh = this->mPptr;
    }
    if (this->mEgptr != 0 && this->mEgptr < mHigh) {
        __setg_unk<C, T>(this, this->mEback, this->mGptr, mHigh);
    }
    off_type base;
    off_type extent = output ? (int)(mHigh - this->mPbase) : (int)(mHigh - this->mEback);
    switch (way) {
    case ios_base::beg:
        base = 0;
        break;
    case ios_base::cur:
        base = output ? (off_type)(int)(this->mPptr - this->mPbase) : (off_type)(int)(this->mGptr - this->mEback);
        break;
    case ios_base::end:
        base = output ? extent : (off_type)(int)(this->mEgptr - this->mEback);
        break;
    default:
        return pos_type(-1);
    }
    off_type position = base + off;
    if (position < 0 || position > extent) {
        return pos_type(-1);
    }
    if ((mMode & ios_base::app) != 0 && output && position != extent) {
        return pos_type(-1);
    }
    if (input) {
        __setg_unk<C, T>(this, this->mEback, this->mEback + (int)position, this->mEgptr);
    }
    if (output) {
        __setp_unk<C, T>(this, this->mPbase, this->mEpptr);
        this->mPptr += (int)position;
    }
    return pos_type(position);
}

template <class C, class T, class A>
typename basic_stringbuf<C, T, A>::pos_type basic_stringbuf<C, T, A>::seekpos(pos_type sp, ios_base::openmode which) {
    if ((which & (ios_base::in | ios_base::out)) == 0) {
        return pos_type(-1);
    }
    int input = which & ios_base::in;
    if ((input && (mMode & ios_base::in) == 0) || ((which = ios_base::openmode(which & ios_base::out)) && (mMode & ios_base::out) == 0)) {
        return pos_type(-1);
    }
    if ((input && this->mGptr == 0) || (which && this->mPptr == 0)) {
        return pos_type(-1);
    }
    if (mHigh < this->mPptr) {
        mHigh = this->mPptr;
    }
    if (this->mEgptr != 0 && this->mEgptr < mHigh) {
        __setg_unk<C, T>(this, this->mEback, this->mGptr, mHigh);
    }
    off_type position = sp.mOff;
    off_type extent = which ? (int)(mHigh - this->mPbase) : (int)(mHigh - this->mEback);
    if (position < 0 || position > extent) {
        return pos_type(-1);
    }
    if ((mMode & ios_base::app) != 0 && which && position != extent) {
        return pos_type(-1);
    }
    if (input) {
        __setg_unk<C, T>(this, this->mEback, this->mEback + (int)position, this->mEgptr);
    }
    if (which) {
        __setp_unk<C, T>(this, this->mPbase, this->mEpptr);
        this->mPptr += (int)position;
    }
    return sp;
}

template <class C, class T>
void basic_streambuf<C, T>::imbue(const locale&) {}

template <class C, class T>
basic_streambuf<C, T>* basic_streambuf<C, T>::setbuf(char_type*, streamsize) {
    return this;
}

template <class C, class T>
typename basic_streambuf<C, T>::pos_type basic_streambuf<C, T>::seekoff(off_type, ios_base::seekdir, ios_base::openmode) {
    return pos_type(-1);
}

template <class C, class T>
typename basic_streambuf<C, T>::pos_type basic_streambuf<C, T>::seekpos(pos_type, ios_base::openmode) {
    return pos_type(-1);
}

template <class C, class T>
streamsize basic_streambuf<C, T>::showmanyc() {
    return 0;
}

// inferred: min() of MSL (by reference: `n` itself stays on the stack)
static inline const streamsize& MinSize_unk(const streamsize& a, const streamsize& b) { return b < a ? b : a; }

// inferred: read a sequence, using uflow when the get area is exhausted
template <class C, class T>
streamsize basic_streambuf<C, T>::xsgetn(char_type* s, streamsize n) {
    streamsize count = MinSize_unk(n, (streamsize)(mEgptr - mGptr));
    if (count > 0) {
        memcpy(s, mGptr, count);
        mGptr += count;
        s += count;
        n -= count;
    }
    streamsize read = count;
    while (n > 0) {
        int_type c;
        if (mGptr < mEgptr) {
            char_type* current = mGptr;
            mGptr = current + 1;
            c = (unsigned char)*current;
        } else {
            c = uflow();
        }
        if (c == -1) {
            break;
        }
        *s = (char_type)c;
        read++;
        s++;
        n--;
    }
    return read;
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::underflow() {
    return -1;
}

// inferred: consume one character after asking underflow to make the get area valid
template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::uflow() {
    if (underflow() == -1) {
        return -1;
    }
    char_type* current = mGptr;
    mGptr = current + 1;
    return (unsigned char)*current;
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::pbackfail(int_type) {
    return -1;
}

// inferred: write a sequence, using overflow when the put area is exhausted
template <class C, class T>
streamsize basic_streambuf<C, T>::xsputn(const char_type* s, streamsize n) {
    streamsize available;
    streamsize remaining = n;
    available = (streamsize)(mEpptr - mPptr);
    streamsize& selected = available < remaining ? available : remaining;
    streamsize count = selected;
    if (count > 0) {
        memcpy(mPptr, s, count);
        mPptr += count;
        s += count;
        remaining -= count;
    }
    streamsize written = count;
    while (remaining > 0) {
        if (sputc(*s++) == -1) {
            break;
        }
        written++;
        remaining--;
    }
    return written;
}

} // namespace std

static inline bool IsSpace_unk(char c) {
    return c == 9 || c == 10 || c == 13 || c == 0x20;
}

// inferred: appends one character (two for a Shift-JIS lead byte) to the buffer
static inline void AppendChar_unk(char* buf, char c) {
    char* end = buf + strlen(buf);
    end[0] = c;
    end[1] = 0;
}

TextParser_unk::TextParser_unk(void* data, void* size)
    : mData((const char*)data), mSize((unsigned int)size), mPos(0) {
    mBuf[0] = 0;
    mType = 0;
    mClosed = 0;
    fn_800E1374();
}

// inferred: true while there is text left
int TextParser_unk::fn_800E0D54() {
    return this->mPos < this->mSize;
}

// inferred: next token
void TextParser_unk::fn_800E0D70() {
    this->mClosed = 0;
    switch (this->mType) {
    case 1:
        while (this->mPos < this->mSize) {
            if (this->mData[this->mPos] == 0x3E) {
                this->mPos++;
                break;
            }
            if (this->mData[this->mPos] == 0x2F && this->mData[this->mPos + 1] == 0x3E) {
                this->mClosed = 1;
                this->mPos += 2;
                break;
            }
            if ((unsigned char)this->mData[this->mPos] >= 0x80) {
                this->mPos++;
            }
            this->mPos++;
        }
        break;
    case 4:
        while (this->mPos < this->mSize) {
            if (this->mData[this->mPos] == 0x3E) {
                this->mPos++;
                break;
            }
            if ((unsigned char)this->mData[this->mPos] >= 0x80) {
                this->mPos++;
            }
            this->mPos++;
        }
        break;
    case 2:
    case 3:
        while (this->mPos < this->mSize) {
            if (this->mData[this->mPos] == 0x3C) {
                break;
            }
            if ((unsigned char)this->mData[this->mPos] >= 0x80) {
                this->mPos++;
            }
            this->mPos++;
        }
        break;
    }
    if (this->mClosed != 0) {
        this->mType = 2;
        return;
    }
    if (this->mData[this->mPos] == 0x3C) {
        if (this->mData[this->mPos + 1] == 0x2F) {
            this->mType = 2;
            this->mPos += 2;
            return;
        }
        if (this->mData[this->mPos + 1] == 0x2D && this->mData[this->mPos + 2] == 0x2D) {
            this->mType = 4;
            this->mPos += 3;
            return;
        }
        this->mType = 1;
        this->mPos++;
        return;
    }
    if (this->mType == 1) {
        this->mType = 3;
        return;
    }
    this->mType = 0;
}

// inferred: name of the current block; the buffer is read through a `const&` alias (registers of the
// inlined string assignment; casi100-20261211)
std::string* TextParser_unk::fn_800E0F84() {
    if (this->mClosed != 0) {
        return &this->mLast;
    }
    this->mBuf[0] = 0;
    for (unsigned int i = this->mPos; i < this->mSize; i++) {
        if (IsSpace_unk(this->mData[i]) || this->mData[i] == 0x3E) {
            break;
        }
        AppendChar_unk(this->mBuf, this->mData[i]);
        if ((unsigned char)this->mData[i] >= 0x80) {
            AppendChar_unk(this->mBuf, this->mData[++i]);
        }
    }
    char* const& buf = this->mBuf;
    this->mName = buf;
    this->mLast = this->mName;
    return &this->mName;
}

// inferred: argument `index` of the current block (quoted strings)
std::string* TextParser_unk::fn_800E114C(int index) {
    this->mBuf[0] = 0;
    if (this->mType != 1) {
        this->mName.clear();
        return &this->mName;
    }
    unsigned int i = this->mPos;
    while (i < this->mSize) {
        if (IsSpace_unk(this->mData[i]) || this->mData[i] == 0x3E) {
            break;
        }
        if ((unsigned char)this->mData[i] >= 0x80) {
            i++;
        }
        i++;
    }
    int count = 0;
    bool quoted = false;
    for (; i < this->mSize; i++) {
        if (this->mData[i] == 0x3E) {
            break;
        }
        if (!quoted && IsSpace_unk(this->mData[i])) {
            continue;
        }
        if (this->mData[i] == 0x22) {
            quoted = !quoted;
            if (!quoted) {
                count++;
            }
        } else if (quoted && index == count) {
            AppendChar_unk(this->mBuf, this->mData[i]);
            if ((unsigned char)this->mData[i] >= 0x80) {
                AppendChar_unk(this->mBuf, this->mData[++i]);
            }
        }
        if (index < count) {
            break;
        }
    }
    char* const& buf = this->mBuf;
    this->mName = buf;
    return &this->mName;
}

// inferred: skips the spaces and the declarations ("<?...?>", "<!...!>")
void TextParser_unk::fn_800E1374() {
    for (;;) {
        while (this->mPos < this->mSize) {
            if (!IsSpace_unk(this->mData[this->mPos])) {
                break;
            }
            if ((unsigned char)this->mData[this->mPos] >= 0x80) {
                this->mPos++;
            }
            this->mPos++;
        }
        if (this->mPos >= this->mSize) {
            return;
        }
        if (this->mData[this->mPos] != 0x3C) {
            return;
        }
        if (this->mData[this->mPos + 1] != 0x3F && this->mData[this->mPos + 1] != 0x21) {
            return;
        }
        this->mPos += 3;
        while (this->mPos < this->mSize) {
            if ((this->mData[this->mPos - 1] == 0x3F || this->mData[this->mPos - 1] == 0x21) &&
                this->mData[this->mPos] == 0x3E) {
                this->mPos++;
                break;
            }
            if ((unsigned char)this->mData[this->mPos] >= 0x80) {
                this->mPos++;
            }
            this->mPos++;
        }
    }
}

template std::basic_ostream<char>::sentry::sentry(std::basic_ostream<char>&); // 0x800E14A4
template std::basic_ostream<char>::sentry::~sentry();                         // 0x800E1630

// inferred: another function of the XML writer that the linker removed (it leaves the copy constructor of std::string, 0x800E19AC, here)
void WriteXmlNode_unk(std::basic_ostream<char>& os, const std::string& s) {
    std::string name = s;
    os << name;
    os << s;
    os << name;
}

template std::basic_ostream<char>& std::basic_ostream<char>::flush();         // 0x800E1A48
template int std::basic_streambuf<char>::sync();
template int std::basic_streambuf<char>::overflow(int);

std::locale std::ios_base::getloc() const {
    return *mLoc;
}

template int std::basic_stringbuf<char>::underflow();
template int std::basic_stringbuf<char>::pbackfail(int);
template int std::basic_stringbuf<char>::overflow(int);
template std::streampos std::basic_stringbuf<char>::seekoff(std::streamoff, std::ios_base::seekdir, std::ios_base::openmode);
template std::streampos std::basic_stringbuf<char>::seekpos(std::streampos, std::ios_base::openmode);
template void std::basic_streambuf<char>::imbue(const std::locale&);
template std::basic_streambuf<char>* std::basic_streambuf<char>::setbuf(char*, std::streamsize);
template std::streampos std::basic_streambuf<char>::seekoff(std::streamoff, std::ios_base::seekdir, std::ios_base::openmode);
template std::streampos std::basic_streambuf<char>::seekpos(std::streampos, std::ios_base::openmode);
template std::streamsize std::basic_streambuf<char>::showmanyc();
template std::streamsize std::basic_streambuf<char>::xsgetn(char*, std::streamsize);
template int std::basic_streambuf<char>::underflow();
template int std::basic_streambuf<char>::uflow();
template int std::basic_streambuf<char>::pbackfail(int);
template std::streamsize std::basic_streambuf<char>::xsputn(const char*, std::streamsize);
