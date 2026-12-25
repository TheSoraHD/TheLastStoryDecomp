// MSL C++ (Metrowerks Standard Library for C++, CodeWarrior for Wii): the classes shared by
// iostream.cpp (streams, console stream buffers, ios_base) and locale.cpp (locale, facets).
// No MSL C++ source is public: written from the assembly; names of types and functions from the RTTI
// strings, the USA LastWorld_tools.rso and the C++ standard, member names invented.
// inferred: private header (name invented); the MSL headers proper are not reconstructed.
#ifndef MSL_CPP_IOSTREAM_LOCALE_UNK_H
#define MSL_CPP_IOSTREAM_LOCALE_UNK_H

#include <exception>

// the C library functions do not throw (macro of the MSL headers; the extab of throw_failure, 0x8068B39C, has no
// cleanup around strlen and strcpy)
#define _MSL_CANT_THROW __attribute__((nothrow))

extern "C" {
unsigned long strlen(const char* s) _MSL_CANT_THROW;
char* strcpy(char* dst, const char* src) _MSL_CANT_THROW;
int strcmp(const char* a, const char* b) _MSL_CANT_THROW;
void free(void* p) _MSL_CANT_THROW;
void* memmove(void* dst, const void* src, unsigned long n) _MSL_CANT_THROW;
void* memcpy(void* dst, const void* src, unsigned long n) _MSL_CANT_THROW;
void* memset(void* dst, int c, unsigned long n) _MSL_CANT_THROW;
wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n) _MSL_CANT_THROW;
int atexit(void (*func)(void)) _MSL_CANT_THROW;
}

namespace std {

// inferred: the MWCC type_info (name first, compared by strcmp)
class type_info {
public:
    bool operator==(const type_info& rhs) const { return strcmp(__type_name, rhs.__type_name) == 0; }

private:
    const char* __type_name;
    const void* __base_types;
};

namespace detail {

template <class T>
struct default_delete {
    void operator()(T* p) const { delete p; }
};

template <class T>
struct default_delete<T[]> {
    void operator()(T* p) const { delete[] p; }
};

} // namespace detail

namespace tr1 {
// inferred: tag of one word, passed by value to the owner below (`li r0, 0; stw r0, 16(r31)` before the owner in
// locale::__global, 0x80692800); value-initialized, nobody reads it; its type is not known
struct __tag_unk {
    void* p_;
};

// inferred: owner of the pointer while shared_ptr(Y*) allocates its counter (destructor 0x80695138)
template <class T, class D>
struct __hold_one_unk {
    __hold_one_unk(T* p, __tag_unk) : ptr_(p) {}
    ~__hold_one_unk();
    void release() { ptr_ = 0; }
    T* ptr_;
};

template <class T, class D>
__hold_one_unk<T, D>::~__hold_one_unk() {
    if (ptr_ != 0) {
        delete ptr_;
    }
}

namespace detail {

class shared_ptr_deleter_common {
public:
    shared_ptr_deleter_common() : use_count_(1), weak_count_(1) {}
    virtual ~shared_ptr_deleter_common() {}
    virtual void* get_deleter(const type_info& ti) const = 0;
    virtual void dispose() = 0;
    void release();

    long use_count_;
    long weak_count_;
};

template <class T, class D>
struct __ptr_deleter_pair : public D {
    explicit __ptr_deleter_pair(T* p) : ptr_(p) {}
    __ptr_deleter_pair(T* p, const D& d) : D(d), ptr_(p) {}
    T* ptr_;
};

template <class T, class D>
class shared_ptr_deleter : public shared_ptr_deleter_common {
public:
    explicit shared_ptr_deleter(T* p) : pair_(p) {}
    shared_ptr_deleter(T* p, const D& d) : pair_(p, d) {}
    virtual void* get_deleter(const type_info& ti) const;
    virtual void dispose() { ((D&)pair_)(pair_.ptr_); }

    __ptr_deleter_pair<T, D> pair_;
};

template <class T, class D>
void* shared_ptr_deleter<T, D>::get_deleter(const type_info& ti) const {
    return ti == typeid(D) ? (void*)&pair_ : 0;
}

} // namespace detail

template <class T, class D>
struct __hold_ptr_unk {
    __hold_ptr_unk(T* p, D& d) : ptr_(p), deleter_(d) {}
    ~__hold_ptr_unk() {
        if (ptr_ != 0) {
            deleter_(ptr_);
        }
    }
    T* release() {
        T* p = ptr_;
        ptr_ = 0;
        return p;
    }
    T* ptr_;
    D& deleter_;
};

template <class T>
class shared_ptr {
public:
    template <class Y>
    explicit shared_ptr(Y* p);
    template <class Y, class D>
    shared_ptr(Y* p, D d) : ptr_(p) {
        __hold_ptr_unk<Y, D> hold(p, d);
        cntrl_ = new detail::shared_ptr_deleter<Y, D>(p, d);
        hold.release();
    }
    shared_ptr(const shared_ptr& r) throw() : ptr_(r.ptr_), cntrl_(r.cntrl_) {
        if (cntrl_ != 0) {
            ++cntrl_->use_count_;
        }
    }
    ~shared_ptr() throw() {
        if (cntrl_ != 0) {
            cntrl_->release();
        }
    }

    T* operator->() const { return ptr_; }
    T* get() const { return ptr_; }

    T* ptr_;
    detail::shared_ptr_deleter_common* cntrl_;
};

template <class T>
template <class Y>
shared_ptr<T>::shared_ptr(Y* p) : ptr_(p) {
    __hold_one_unk<Y, std::detail::default_delete<Y> > hold(p, __tag_unk());
    cntrl_ = new detail::shared_ptr_deleter<Y, std::detail::default_delete<Y> >(p);
    hold.release();
}

} // namespace tr1

// inferred: the text of the exceptions, a counted copy (one class shared by failure, runtime_error and logic_error:
// their destructors test the address of the member twice, 0x8068B47C, and the constructor is one inline level deeper)
class __refstring_unk {
public:
    explicit __refstring_unk(const char* s)
        : p_(new char[strlen(s) + 1], std::detail::default_delete<char[]>()) {
        strcpy(p_.get(), s);
    }
    const char* get() const { return p_.get(); }

private:
    tr1::shared_ptr<char> p_;
};

class runtime_error : public exception {
public:
    explicit runtime_error(const char* what_arg) : what_(what_arg) {}
    virtual ~runtime_error();
    virtual const char* what() const;

private:
    __refstring_unk what_;
};

// inferred: vtables 0x807BBF38 (logic_error) and 0x807BBF10 (length_error); what() 0x80694320 is shared
class logic_error : public exception {
public:
    explicit logic_error(const char* what_arg) : what_(what_arg) {}
    virtual const char* what() const { return what_.get(); }

private:
    __refstring_unk what_;
};

class length_error : public logic_error {
public:
    explicit length_error(const char* what_arg) : logic_error(what_arg) {}
};

class out_of_range : public logic_error {
public:
    explicit out_of_range(const char* what_arg) : logic_error(what_arg) {}
};

typedef unsigned long size_t;
typedef long streamsize;
typedef long long streamoff;
typedef int mbstate_t;

} // namespace std

void operator delete(void* p) throw();
inline void* operator new(std::size_t, void* p) throw() { return p; }

namespace std {
template <class T>
inline const T& max(const T& a, const T& b) {
    return a < b ? b : a;
}
template <class T>
inline const T& min(const T& a, const T& b) {
    return b < a ? b : a;
}
} // namespace std
inline void operator delete(void*, void*) throw() {}

// the whence values of the C library (stdio.h)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
// the MSL C getc macro (stdio.h)
#define getc(file) ((file)->buffer_len-- ? (int)*(file)->buffer_ptr++ : __get_char(file))

// the MSL C FILE (see PowerPC_EABI_Support/MSL_C/MSL_Common/file_struc.h; not included: its types.h
// declares operator new without an exception specification)
struct _FILE {
    unsigned char m00[0x24];
    unsigned char* buffer_ptr; // 0x24
    unsigned long buffer_len;  // 0x28
    unsigned char m2C[0x24];
};
extern "C" {
int __get_char(_FILE* file);
int ungetc(int c, _FILE* file);
extern _FILE __files[];
int fflush(_FILE* file);
std::size_t fwrite(const void* p, std::size_t size, std::size_t n, _FILE* file);
}

namespace Metrowerks {

// inferred: the MSL mutexes of a single-threaded build (empty)
class mutex {
public:
    mutex() {}
    ~mutex() {}
    void lock() {}
    void unlock() {}
};

// inferred: the locale tables use a mutex type of their own (its lock has its own destructor, 0x80691EE4)
class recursive_mutex {
public:
    recursive_mutex() {}
    ~recursive_mutex() {}
    void lock() {}
    void unlock() {}
};

// inferred: lock guard (0x8068BA70 ctor, 0x8068BA80 dtor)
template <class M>
class scoped_lock {
public:
    explicit scoped_lock(M& m) : m_(m), locked_(true) { m_.lock(); }
    ~scoped_lock() {
        if (locked_) {
            m_.unlock();
        }
    }

private:
    M& m_;
    bool locked_;
};

} // namespace Metrowerks

namespace std {

template <class stateT>
class fpos {
public:
    fpos(streamoff off) : off_(off), st_() {}
    operator streamoff() const { return off_; }

    streamoff off_;
    stateT st_;
};

template <class C>
struct char_traits;

template <>
struct char_traits<char> {
    static unsigned long length(const char* s) { return strlen(s); }
    typedef char char_type;
    typedef int int_type;
    static int_type eof() { return -1; }
    static bool eq(char_type a, char_type b) { return a == b; }
    static char_type* copy(char_type* s1, const char_type* s2, size_t n) { return (char_type*)memcpy(s1, s2, n); }
    static bool eq_int_type(int_type a, int_type b) { return a == b; }
    static int_type not_eof(int_type c) { return eq_int_type(c, eof()) ? ~eof() : c; }
    static char_type to_char_type(int_type c) { return (char_type)c; }
    static int_type to_int_type(char_type c) { return (unsigned char)c; }
};

template <>
struct char_traits<wchar_t> {
    typedef wchar_t char_type;
    typedef unsigned short int_type;
    static int_type eof() { return 0xFFFF; }
    static bool eq(char_type a, char_type b) { return a == b; }
    static char_type* copy(char_type* s1, const char_type* s2, size_t n) { return wmemcpy(s1, s2, n); }
    static bool eq_int_type(int_type a, int_type b) { return a == b; }
    static int_type not_eof(int_type c) { return eq_int_type(c, eof()) ? ~eof() : c; }
    static char_type to_char_type(int_type c) { return (char_type)c; }
    static int_type to_int_type(char_type c) { return (int_type)c; }
};

struct __locale_imp;

class locale {
public:
    class facet {
    public:
        // inferred: drops one reference, returns the facet when it is no longer used
        facet* __release_unk() {
            if (--refs_ == 0) {
                return this;
            }
            return 0;
        }

    protected:
        friend struct __locale_imp;
        explicit facet(size_t refs = 0) : refs_(refs) {}
        virtual ~facet() {}

        size_t refs_;
    };

    class id {
    public:
        id() {}
        size_t get() {
            if (id_ == 0) {
                id_ = ++__id_count_;
            }
            return id_;
        }

        size_t id_;
        static size_t __id_count_;
    };

    locale() throw() : imp_(__global().imp_) {}
    locale(const locale& loc) throw() : imp_(loc.imp_) {}
    ~locale() {}

    static const locale& classic() throw();
    static locale& __global() throw();

private:
    explicit locale(__locale_imp* imp);
    explicit locale(const tr1::shared_ptr<__locale_imp>& imp);

public:

    tr1::shared_ptr<__locale_imp> imp_;
};

class ios_base {
public:
    class failure; // defined behind ios_base: the original emits its vtable before the one of ios_base

    enum event { erase_event, imbue_event, copyfmt_event };
    typedef void (*event_callback)(event ev, ios_base& ios, int index);
    enum iostate { goodbit = 0, badbit = 1, eofbit = 2, failbit = 4 };
    enum fmtflags { skipws = 0x0002, dec = 0x1000, unitbuf = 0x2000 };
    enum openmode { app = 0x01, ate = 0x02, binary = 0x04, in = 0x08, out = 0x10, trunc = 0x20 };
    enum seekdir { beg = 1, cur = 2, end = 4 };

    class Init {
    public:
        Init();
        ~Init();

    private:
        static int init_cnt_;
    };

    virtual ~ios_base();
    void throw_failure(const char* msg);
    unsigned short setf(unsigned short flags) {
        unsigned short old = flags_;
        flags_ |= flags;
        return old;
    }
    locale getloc() const _MSL_CANT_THROW;
    unsigned short flags() const { return flags_; }
    iostate rdstate() const { return state_; }
    iostate exceptions() const { return exceptions_; }
    bool good() const { return state_ == 0; }
    bool fail() const { return (state_ & (badbit | failbit)) != 0; }
    void clear(iostate state = goodbit) {
        state_ = state;
        if (rdbuf_ == 0) {
            state_ = (iostate)(state_ | badbit);
        }
        // inferred: the exception mask in a local, then state & mask (the original loads the mask first and
        // ands the state with it: basic_ostream<wchar_t>::flush and sentry, mixto4-20261213)
        iostate e = exceptions_;
        if (state_ & e) {
            throw_failure("ios_base failure in clear");
        }
    }
    void setstate(iostate state) { clear((iostate)(rdstate() | state)); }
    // inferred: sets a state bit without the exception check (used by the catch blocks of the sentry and flush)
    void __setstate_nothrow_unk(iostate state) { state_ = (iostate)(state_ | state); }

protected:
    ios_base() {}
    void init(void* sb);
    void __call_callbacks_unk(event ev) {
        for (unsigned long i = ncallbacks_; i != 0;) {
            --i;
            callbacks_[i].fn_(ev, *this, callbacks_[i].index_);
        }
    }

    struct __callback {
        event_callback fn_;
        int index_;
    };

    __callback* callbacks_;       // 0x04
    unsigned long ncallbacks_;    // 0x08
    unsigned long callbacks_cap_; // 0x0C
    long* iwords_;                // 0x10
    unsigned long niwords_;       // 0x14
    void** pwords_;               // 0x18
    unsigned long npwords_;       // 0x1C
    locale* loc_;                 // 0x20
    void* rdbuf_;                 // 0x24
    streamsize precision_;        // 0x28
    streamsize width_;            // 0x2C
    unsigned short flags_;        // 0x30
    iostate state_;               // 0x32 (one byte with -enum min)
    iostate exceptions_;          // 0x33
};

class ios_base::failure : public exception {
public:
    explicit failure(const char* msg) : what_(msg) {}
    virtual const char* what() const throw() { return what_.get(); }

private:
    __refstring_unk what_;
};


struct input_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};

template <class T>
class allocator {};

// inferred: the MSL basic_string (12 bytes, short-string optimisation; see docs/msl_cpp.md and
// include/std/string.h). reserve and do_replace are out of line (weak copies kept by the game, 0x80013DC4)
template <class T, class Traits = char_traits<T>, class Alloc = allocator<T> >
class basic_string {
public:
    typedef unsigned long size_type;
    typedef T* iterator;
    static const size_type npos = (size_type)-1;
    enum { __min_cap = (12 - 1) / sizeof(T) };

    basic_string() { __zero(); }
    // inferred: inlined in the num_put helper 0x80693AB8 (a short string is copied word by word)
    basic_string(const basic_string& str) {
        if (!str.is_long()) {
            mRaw = str.mRaw;
        } else {
            __zero();
            reserve(str.mLong.mSize);
            do_replace(0, 0, str.mLong.mData, str.mLong.mData + str.mLong.mSize, random_access_iterator_tag());
        }
    }
    // inferred: inlined in 0x80693AB8 with pos 0 (both min of n and the size are kept)
    basic_string(const basic_string& str, size_type pos, size_type n);
    basic_string(const T* s) {
        __zero();
        size_type n = Traits::length(s);
        reserve(n);
        do_replace(0, 0, s, s + n, random_access_iterator_tag());
    }
    ~basic_string() {
        if (is_long()) {
            ::operator delete(mLong.mData);
        }
    }
    basic_string& do_replace(size_type pos, size_type n1, const T* j1, const T* j2, random_access_iterator_tag tag);
    void reserve(size_type res_arg);
    basic_string& replace(size_type pos, size_type n1, size_type n2, T c);
    bool is_long() const { return *(const unsigned long*)this >> 31; }
    size_type size() const { return !is_long() ? (mShort.mSize & 0x7F) : mLong.mSize; }
    static size_type __max_unk() { return ((size_type)-1 >> 1) / sizeof(T) - 1; }
    static size_type __round_unk(size_type n) { return (n + (16 / sizeof(T) - 1)) & ~(16 / sizeof(T) - 1); }
    void __set_size_unk(size_type n) {
        if (is_long()) {
            mLong.mSize = n;
        } else {
            mShort.mSize = n;
        }
    }
    const T* data() const { return !is_long() ? (const T*)this + 1 : mLong.mData; }
    iterator begin() { return !is_long() ? (T*)this + 1 : mLong.mData; }
    iterator end() {
        T* d;
        size_type sz;
        if (!is_long()) {
            d = mShort.mData;
            sz = mShort.mSize & 0x7F;
        } else {
            d = mLong.mData;
            sz = mLong.mSize;
        }
        return d + sz;
    }
    T& operator[](size_type i) { return (!is_long() ? (T*)this + 1 : mLong.mData)[i]; }
    const T& operator[](size_type i) const { return (!is_long() ? (const T*)this + 1 : mLong.mData)[i]; }
    // inferred: the digits of 0x80693884 are added with +=; one more inline level than push_back puts the
    // character below the iterator tags on the stack, as in the original
    basic_string& insert(size_type pos, const T* s, size_type n) {
        return do_replace(pos, 0, s, s + n, random_access_iterator_tag());
    }
    basic_string& insert(size_type pos1, const basic_string& str, size_type pos2, size_type n) {
        const T* d;
        size_type sz;
        if (!str.is_long()) {
            d = str.mShort.mData;
            sz = str.mShort.mSize & 0x7F;
        } else {
            d = str.mLong.mData;
            sz = str.mLong.mSize;
        }
        n = std::min(n, sz - pos2);
        return do_replace(pos1, 0, d + pos2, d + pos2 + n, random_access_iterator_tag());
    }
    void push_back(T c) { insert(size(), &c, 1); }
    basic_string& operator+=(T c) {
        push_back(c);
        return *this;
    }
    iterator insert(iterator p, T c) {
        size_type pos = p - begin();
        do_replace(pos, 0, &c, &c + 1, random_access_iterator_tag());
        return begin() + pos;
    }
    void resize(size_type n, T c) {
        size_type sz = size();
        if (n > sz) {
            replace(sz, 0, n - sz, c);
        } else {
            replace(n, sz - n, 0, c);
        }
    }
    void resize(size_type n) { resize(n, T()); }
    size_type find_first_not_of(T c, size_type pos = 0) const {
        const T* d;
        size_type sz;
        if (!is_long()) {
            d = mShort.mData;
            sz = mShort.mSize & 0x7F;
        } else {
            d = mLong.mData;
            sz = mLong.mSize;
        }
        if (pos < sz) {
            const T* e = d + sz;
            for (const T* p = d + pos; p < e; ++p) {
                if (!Traits::eq(*p, c)) {
                    return p - d;
                }
            }
        }
        return npos;
    }
    void __zero() {
        unsigned long (&a)[3] = mRaw.mWords;
        for (unsigned int i = 0; i < 3; i++) {
            a[i] = 0;
        }
    }

    struct Long {
        unsigned long mCap;
        unsigned long mSize;
        T* mData;
    };
    struct Raw {
        unsigned long mWords[3];
    };
    struct Short {
        unsigned char mSize;
        T mData[__min_cap];
    };
    union {
        Raw mRaw;
        Long mLong;
        Short mShort;
    };
};

template <class T, class Traits, class Alloc>
basic_string<T, Traits, Alloc>::basic_string(const basic_string& str, size_type pos, size_type n) {
    __zero();
    if (pos > str.size()) {
        throw out_of_range("basic_string: out_of_range");
    }
    reserve(std::min(n, str.size() - pos));
    insert(0, str, pos, n);
}

typedef basic_string<char> string;

// inferred: the MSL vector (data, size, capacity); its destructor is inlined through four levels
template <class T>
struct __vec_storage_unk {
    ~__vec_storage_unk() throw() {
        if (data_ != 0) {
            clear();
            ::operator delete(data_);
        }
    }
    void clear() {
        size_t n = size_;
        allocator<T> a = allocator<T>();
        size_t& size = size_;
        size -= n;
    }

    T* data_;
    size_t size_;
    size_t cap_;
};

template <class T>
struct __vec_base_unk : public __vec_storage_unk<T> {};

template <class T>
struct __vec_imp_unk : public __vec_base_unk<T> {};

// inferred: temporary buffer of the reallocation of resize ({data, size, capacity, &capacity of the vector,
// first element}); its fields are cleared through a word pointer and it is freed by the storage destructor
// inferred: empty tag passed by value (its byte is cleared before each call, 0x80692114-0x80692694); every step of
// resize has an overload that adds it, one inline level more (order of the stack slots)
struct __vec_true_unk {};

template <class T>
struct __vec_split_unk : public __vec_storage_unk<T> {
    __vec_split_unk(void* alloc) {
        unsigned long* w = (unsigned long*)this;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        alloc_ = alloc;
        start_ = 0;
    }
    // inferred: the size is cleared in the destructor (stw after the null test of `this`, 0x806925C0)
    ~__vec_split_unk() throw() { this->size_ = 0; }
    T* begin() { return this->data_ + start_; }
    void __allocate_unk(size_t n) { __allocate_unk(n, __vec_true_unk()); }
    void __append_zero_unk(size_t n) { __append_zero_unk(n, __vec_true_unk()); }
    void __push_front_unk(T* first, T* last) { __push_front_unk(first, last, __vec_true_unk()); }
    void __allocate_unk(size_t n, __vec_true_unk);
    void __append_zero_unk(size_t n, __vec_true_unk) {
        memset(begin() + this->size_, 0, n * sizeof(T));
        this->size_ += n;
    }
    void __push_front_unk(T* first, T* last, __vec_true_unk) {
        size_t n = ((char*)last - (char*)first) / (int)sizeof(T);
        start_ -= n;
        memcpy(this->data_ + start_, first, n * sizeof(T));
        memset(first, 0, n * sizeof(T));
        this->size_ += n;
    }

    void* alloc_;
    size_t start_;
};

template <class T>
inline void __vec_swap_unk(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

template <class T>
inline const T& __vec_max_unk(const T& a, const T& b) {
    return (a < b) ? b : a;
}

template <class T>
class vector : public __vec_imp_unk<T> {
public:
    vector() {
        this->data_ = 0;
        this->size_ = 0;
        this->cap_ = 0;
    }
    size_t size() const { return this->size_; }
    T* begin() { return this->data_; }
    T* end() { return this->data_ + this->size_; }
    const T* begin() const { return this->data_; }
    const T* end() const { return this->data_ + this->size_; }
    T& operator[](size_t i) { return this->data_[i]; }
    size_t max_size() const { return size_t(-1) / sizeof(T); }

    // inferred: insertion of one POD element (0x80694790, 0x80694C38); the out-of-line helper takes an
    // empty tag by value (its byte is cleared on the stack before each call)
    // inferred: the position travels in an iterator (a struct with the pointer), as in the MSL; the increment of the
    // pointer goes before `this` in the calls of range_map::insert
    struct __iter_unk {
        T* p_;
    };
    T* insert(__iter_unk pos, const T& x) { return __insert_one_unk(pos.p_, x, __vec_pod_tag_unk()); }
    T* insert(T* pos, const T& x) {
        __iter_unk i;
        i.p_ = pos;
        return insert(i, x);
    }
    // inferred: inlined in __locale_imp::replace (pointer elements, new ones are null)
    void resize(size_t n) {
        if (n > this->size_) {
            __append_unk(n - this->size_);
        } else if (n < this->size_) {
            __erase_end_unk(this->size_ - n);
        }
    }
    void __append_unk(size_t n) { __append_unk(n, __vec_true_unk()); }
    void __erase_end_unk(size_t n) { __erase_end_unk(n, __vec_true_unk()); }
    void __erase_end_unk(size_t n, __vec_true_unk) {
        size_t& size = this->size_;
        size -= n;
    }

private:
    struct __vec_pod_tag_unk {};
    T* __insert_one_unk(T* pos, const T& x, __vec_pod_tag_unk);
    // inferred: capacity after growing by n; insert computes it twice, first with the result dropped (__expand_by_unk)
    const size_t& __cap_ref_unk() const { return this->cap_; }
    static size_t __next_cap_unk(size_t cap, const size_t& n) {
        if (cap < size_t(-1) / sizeof(T) / 3) {
            cap += __vec_max_unk(size_t((cap + 1) * 3 / 5), n);
        } else if (cap < size_t(-1) / sizeof(T) / 3 * 2) {
            size_t g = (cap + 1) / 2;
            cap += __vec_max_unk(g, n);
        } else {
            cap = size_t(-1) / sizeof(T);
        }
        return cap;
    }
    static void __next_cap_out_unk(size_t cap, const size_t& n, size_t& r) {
        if (cap < size_t(-1) / sizeof(T) / 3) {
            r = cap + __vec_max_unk(size_t((cap + 1) * 3 / 5), n);
        } else if (cap < size_t(-1) / sizeof(T) / 3 * 2) {
            r = cap + __vec_max_unk(size_t((cap + 1) / 2), n);
        } else {
            r = size_t(-1) / sizeof(T);
        }
    }
    static void __drop_cap_unk(size_t cap, const size_t& n) {
        if (cap < size_t(-1) / sizeof(T) / 3) {
            cap += __vec_max_unk(size_t((cap + 1) * 3 / 5), n);
        } else if (cap < size_t(-1) / sizeof(T) / 3 * 2) {
            size_t g = (cap + 1) / 2;
            cap += __vec_max_unk(g, n);
        } else {
            cap = size_t(-1) / sizeof(T);
        }
    }
    bool __expand_by_unk(size_t n);
    void __check_len_unk(size_t cap, size_t n);
    size_t __grow_by_unk(size_t n);
    void __check_cap_unk(size_t cap);
    // inferred: one inline level more: the exception object goes below the other two on the stack
    void __check_cap2_unk(size_t cap) { __check_cap_unk(cap); }
    static T* __copy_n_unk(const T* first, size_t n, T* dst) {
        memmove(dst, first, n * sizeof(T));
        return dst + n;
    }
    void __append_unk(size_t n, __vec_true_unk) {
        if (n > this->cap_ || this->size_ > this->cap_ - n) {
            __expand_append_unk(this->size_ + n - this->cap_);
        } else {
            memset(this->data_ + this->size_, 0, n * sizeof(T));
            this->size_ += n;
            return;
        }
        __realloc_append_unk(n);
    }
    void __realloc_append_unk(size_t n) {
        __vec_split_unk<int> buf(&this->cap_);
        size_t cap = __grow_append1_unk(n);
        buf.__allocate_unk(cap);
        buf.start_ = this->size_;
        buf.__append_zero_unk(n);
        buf.__push_front_unk((int*&)this->data_, (int*&)this->data_ + this->size_);
        __swap_out_unk(buf);
    }
    void __swap_out_unk(__vec_split_unk<int>& buf) { __swap_out_unk(buf, __vec_true_unk()); }
    void __swap_out_unk(__vec_split_unk<int>& buf, __vec_true_unk) {
        this->size_ = 0;
        __vec_swap_unk(this->cap_, buf.cap_);
        __vec_swap_unk((int*&)this->data_, buf.data_);
        this->size_ = buf.size_;
    }
    void __expand_append_unk(size_t n) { __expand_append_unk(this->cap_, n, __vec_true_unk()); }
    void __expand_append_unk(size_t cap, size_t n, __vec_true_unk);
    size_t __grow_append_unk(size_t n);
    size_t __grow_append1_unk(size_t n) { return __grow_append_unk(n); }
    static T* __copy_unk(const T* first, const T* last, T* dst) {
        size_t n = last - first;
        memmove(dst, first, n * sizeof(T));
        return dst + n;
    }
    static T* __move_backward_unk(const T* first, const T* last, T* dlast) {
        size_t n = last - first;
        dlast -= n;
        memmove(dlast, first, n * sizeof(T));
        return dlast;
    }
};

template <class T>
void vector<T>::__check_cap_unk(size_t cap) {
    if (cap > max_size()) {
        throw length_error("vector length error");
    }
}

template <class T>
T* vector<T>::__insert_one_unk(T* pos, const T& x, __vec_pod_tag_unk) {
    const size_t* cap0 = &this->cap_;
    if (this->size_ < *cap0 || __expand_by_unk(1)) {
        T* last = this->data_ + this->size_;
        const T* px = &x;
        if (pos <= px && px < last) {
            ++px;
        }
        ++this->size_;
        __move_backward_unk(pos, last, last + 1);
        *pos = *px;
    } else {
        T* old = this->data_;
        size_t idx = pos - old;
        size_t cap = __grow_by_unk(1);
        __check_cap2_unk(cap);
        this->data_ = (T*)::operator new(cap * sizeof(T));
        this->cap_ = cap;
        this->data_[idx] = x;
        if (old != 0) {
            T* d = __copy_n_unk(old, (old + idx) - old, this->data_);
            __copy_unk(old + idx, old + this->size_, d + 1);
            ::operator delete(old);
        }
        ++this->size_;
        pos = this->data_ + idx;
    }
    return pos;
}

template <class T>
void vector<T>::__check_len_unk(size_t cap, size_t n) {
    if (max_size() - cap < n) {
        throw length_error("vector length error");
    }
}

template <class T>
bool vector<T>::__expand_by_unk(size_t n) {
    size_t cap = __cap_ref_unk();
    __check_len_unk(cap, n);
    __drop_cap_unk(cap, n);
    return false;
}

template <class T>
void vector<T>::__expand_append_unk(size_t cap, size_t n, __vec_true_unk) {
    if (n > max_size() - cap) {
        throw length_error("vector length error");
    }
    __drop_cap_unk(cap, n);
}

template <class T>
size_t vector<T>::__grow_append_unk(size_t k) {
    const size_t n = this->size_ + k - this->cap_;
    size_t cap = this->cap_;
    if (n > max_size() - cap) {
        throw length_error("vector length error");
    }
    size_t r;
    __next_cap_out_unk(cap, n, r);
    return r;
}

template <class T>
void __vec_split_unk<T>::__allocate_unk(size_t n, __vec_true_unk) {
    if (n > size_t(-1) / sizeof(T)) {
        throw length_error("vector length error");
    }
    this->data_ = (T*)::operator new(n * sizeof(T));
    this->cap_ = n;
}

template <class T>
size_t vector<T>::__grow_by_unk(size_t n) {
    size_t cap = __cap_ref_unk();
    if (max_size() - cap < n) {
        throw length_error("vector length error");
    }
    size_t c = __next_cap_unk(cap, n);
    return c;
}

// inferred: the facet table of a locale (vector of facet pointers at 0x00, the name at 0x0C)
struct __locale_imp {
    explicit __locale_imp(const char* name) : name_(name) {}
    ~__locale_imp() throw();
    void replace(locale::facet* f, size_t id);
    // inferred: installs a new facet in the slot of its id (an inline level above replace)
    template <class Facet>
    void __install_unk(Facet* f) {
        replace(f, Facet::id.get());
    }

    vector<locale::facet*> facets_; // 0x00
    string name_;                   // 0x0C
};

inline locale::locale(__locale_imp* imp) : imp_(imp) {}
inline locale::locale(const tr1::shared_ptr<__locale_imp>& imp) : imp_(imp) {}

template <class Facet>
inline const Facet& use_facet(const locale& loc) {
    // inferred: an empty object is built first (its byte is cleared at the start of every inlined copy)
    detail::default_delete<Facet> d = detail::default_delete<Facet>();
    // inferred: seventeen empty asserts (the original goes over the inlining budget in Init, 0x8068B770: what the
    // missing statements of use_facet were is not known)
    ((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);
    ((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);((void)0);
    size_t i = Facet::id.get();
    const locale::facet* f;
    if (i >= loc.imp_->facets_.size() || (f = loc.imp_->facets_[i]) == 0) {
        Facet* nf = new Facet;
        loc.imp_->__install_unk(nf);
        f = loc.imp_->facets_[i];
    }
    return *(const Facet*)f;
}

} // namespace std

// inferred: the classic tables of MSL C (classification, tolower and toupper maps)
extern "C" {
extern const unsigned short __ctype_mapC[];
extern const char __lower_mapC[];
extern const char __upper_mapC[];
}

namespace std {

class ctype_base {
public:
    typedef unsigned short mask;
    // inferred: values from the tables of the ctype<wchar_t> constructor (0x80692C3C)
    enum __mask_unk {
        alpha = 0x0001,
        blank = 0x0002,
        cntrl = 0x0004,
        digit = 0x0008,
        graph = 0x0010,
        lower = 0x0020,
        print = 0x0040,
        punct = 0x0080,
        space = 0x0100,
        upper = 0x0200,
        xdigit = 0x0400
    };
};

// inferred: the combined masks of the ctype<wchar_t> tables are built at run time (stack temporaries)
inline ctype_base::__mask_unk operator|(ctype_base::__mask_unk a, ctype_base::__mask_unk b) {
    return ctype_base::__mask_unk((int)a | (int)b);
}

template <class C>
class ctype;

template <>
class ctype<char> : public locale::facet, public ctype_base {
public:
    explicit ctype(const mask* tab = 0, bool del = false, size_t refs = 0);
    char widen(char c) const { return do_widen(c); }

    static locale::id id;

protected:
    virtual ~ctype();
    virtual char do_toupper(char c) const;
    virtual const char* do_toupper(char* low, const char* high);
    virtual char do_tolower(char c) const;
    virtual const char* do_tolower(char* low, const char* high);
    virtual char do_widen(char c) const;
    virtual const char* do_widen(const char* low, const char* high, char* to) const;
    virtual char do_narrow(char c, char dfault) const;
    virtual const char* do_narrow(const char* low, const char* high, char dfault, char* to) const;

    const mask* table_;           // 0x08
    const char* lower_;           // 0x0C
    const char* upper_;           // 0x10
    bool del_;                    // 0x14
};

// inferred: only what the ctype<wchar_t> constructor uses (min/max are calls: their results go to the stack)
template <class T>
class numeric_limits;

template <>
class numeric_limits<wchar_t> {
public:
    static wchar_t min() throw() { return 0; }
    static wchar_t max() throw() { return 0xFFFF; }
};

// inferred: a table of character ranges [lo, hi], each mapped linearly to c * mul + add (sorted by hi)
template <class T>
struct __range_entry_unk {
    wchar_t lo_;
    wchar_t hi_;
    T mul_;
    T add_;
};

// inferred: helpers over a vector of ranges (the facet members are plain vectors: the constructor's cleanup
// calls the vector destructors 0x80692EFC/0x80692F78 directly)
template <class T>
struct __range_map_unk {
    typedef __range_entry_unk<T> entry;
    typedef vector<entry> table;

    // inferred: comparison and advance by helpers (as the iterator class and functor of the MSL lower_bound): the middle
    // element is then no variable but a repeated expression, which gets its register after all the others
    static bool __less_unk(const entry& e, const wchar_t& c) { return e.hi_ < c; }
    static const entry* __next_unk(const entry* p, int n) { return p + n; }
    static const entry* __lower_bound_unk(const entry* first, const entry* last, const wchar_t& c) {
        int n = last - first;
        while (n > 0) {
            int half = n / 2;
            if (__less_unk(*__next_unk(first, half), c)) {
                first = __next_unk(first, half) + 1;
                n -= half + 1;
            } else {
                n = half;
            }
        }
        return first;
    }
    // inferred: the search of insert compares two entries (its key is read again in the loop and hoisted out of it)
    static bool __less2_unk(const entry& a, const entry& b) { return a.hi_ < b.lo_; }
    static const entry* __lower_bound2_unk(const entry* first, const entry* last, const entry& c) {
        int n = last - first;
        while (n > 0) {
            int half = n / 2;
            if (__less2_unk(*__next_unk(first, half), c)) {
                first = __next_unk(first, half) + 1;
                n -= half + 1;
            } else {
                n = half;
            }
        }
        return first;
    }
    static T find(const table& t, const wchar_t& c) {
        const entry* first = __lower_bound_unk(t.begin(), t.end(), c);
        // inferred: the end is read again through another reference to the table (the original reloads it)
        const table& tt = t;
        bool miss = true;
        if (first != tt.end() && __contains_unk(*first, c)) {
            miss = false;
        }
        if (miss) {
            return 0;
        }
        return c * first->mul_ + first->add_;
    }
    static void insert(table& t, const wchar_t& lo, const wchar_t& hi, const T& vlo, const T& vhi);
    static void insert(table& t, const wchar_t& lo, const wchar_t& hi, const T& v) { insert(t, lo, hi, v, v); }
    static void insert(table& t, const wchar_t& c, const T& v) { insert(t, c, c, v, v); }
    static bool __contains_unk(const entry& e, const wchar_t& c) { return !(c < e.lo_) && !(e.hi_ < c); }
};

template <class T>
void __range_map_unk<T>::insert(table& t, const wchar_t& lo, const wchar_t& hi, const T& vlo, const T& vhi) {
    entry e;
    e.lo_ = lo;
    e.hi_ = hi;
    T mul;
    if (lo != hi) {
        mul = (vhi - vlo) / (hi - lo);
    } else {
        mul = 0;
    }
    e.mul_ = mul;
    e.add_ = vlo - mul * lo;
    entry* i = (entry*)__lower_bound2_unk(t.begin(), t.end(), e);
    const table& tt = t;
    bool miss = i == tt.end() || e.hi_ < i->lo_;
    if (miss) {
        t.insert(i, e);
        return;
    }
    size_t idx = i - tt.begin();
    entry old = *i;
    if (old.lo_ < e.lo_) {
        i->hi_ = e.lo_ - 1;
        ++i;
        ++idx;
        t.insert(i, e);
    } else {
        *i = e;
    }
    if (e.hi_ < old.hi_) {
        i = (entry*)__next_unk(t.begin(), idx + 1);
        old.lo_ = e.hi_ + 1;
        t.insert(i, old);
    }
}

template <>
class ctype<wchar_t> : public locale::facet, public ctype_base {
public:
    // inferred: the order of these two gives the order of the copies of insert (0x806943B8 wchar_t, 0x806945A4 mask)
    typedef __range_map_unk<mask>::table __mask_table_unk;
    typedef __range_map_unk<wchar_t>::table __case_table_unk;
    explicit ctype(size_t refs = 0);
    wchar_t widen(char c) const { return do_widen(c); }

    static locale::id id;

protected:
    virtual ~ctype();
    virtual bool do_is(mask m, wchar_t c) const {
        mask v = __range_map_unk<mask>::find(table_, c);
        return (mask)(v & m) != 0;
    }
    virtual const wchar_t* do_is(const wchar_t* low, const wchar_t* high, mask* vec) const;
    virtual const wchar_t* do_scan_is(mask m, const wchar_t* low, const wchar_t* high) const;
    virtual const wchar_t* do_scan_not(mask m, const wchar_t* low, const wchar_t* high) const;
    virtual wchar_t do_toupper(wchar_t c) const { return __range_map_unk<wchar_t>::find(upper_, c); }
    virtual const wchar_t* do_toupper(wchar_t* low, const wchar_t* high) const;
    virtual wchar_t do_tolower(wchar_t c) const { return __range_map_unk<wchar_t>::find(lower_, c); }
    virtual const wchar_t* do_tolower(wchar_t* low, const wchar_t* high) const;
    virtual wchar_t do_widen(char c) const { return c; }
    virtual const char* do_widen(const char* low, const char* high, wchar_t* to) const;
    virtual char do_narrow(wchar_t c, char dfault) const;
    virtual const wchar_t* do_narrow(const wchar_t* low, const wchar_t* high, char dfault, char* to) const;

    __mask_table_unk table_; // 0x08
    __case_table_unk lower_; // 0x14
    __case_table_unk upper_; // 0x20
};

template <class I, class E, class S>
class codecvt;

class codecvt_base {
public:
    enum result { ok, partial, error, noconv };
};

template <>
class codecvt<char, char, int> : public locale::facet, public codecvt_base {
public:
    explicit codecvt(size_t refs = 0);
    result out(int& state, const char* from, const char* from_end, const char*& from_next, char* to, char* to_end,
               char*& to_next) const {
        return do_out(state, from, from_end, from_next, to, to_end, to_next);
    }
    result in(int& state, const char* from, const char* from_end, const char*& from_next, char* to, char* to_end,
              char*& to_next) const {
        return do_in(state, from, from_end, from_next, to, to_end, to_next);
    }
    result unshift(int& state, char* to, char* to_end, char*& to_next) const {
        return do_unshift(state, to, to_end, to_next);
    }
    int length(int& state, const char* from, const char* end, size_t max) const {
        return do_length(state, from, end, max);
    }
    bool always_noconv() const throw() { return do_always_noconv(); }
    int encoding() const throw() { return do_encoding(); }
    int max_length() const throw() { return do_max_length(); }

    static locale::id id;

protected:
    virtual ~codecvt();
    virtual result do_out(int& state, const char* from, const char* from_end, const char*& from_next, char* to,
                          char* to_end, char*& to_next) const {
        from_next = from;
        to_next = to;
        return noconv;
    }
    virtual result do_in(int& state, const char* from, const char* from_end, const char*& from_next, char* to,
                         char* to_end, char*& to_next) const {
        from_next = from;
        to_next = to;
        return noconv;
    }
    virtual result do_unshift(int& state, char* to, char* to_end, char*& to_next) const {
        to_next = to;
        return noconv;
    }
    virtual int do_encoding() const throw() { return 1; }
    virtual bool do_always_noconv() const throw() { return true; }
    virtual int do_length(int& state, const char* from, const char* end, size_t max) const;
    virtual int do_max_length() const throw() { return 1; }
};

template <>
class codecvt<wchar_t, char, int> : public locale::facet, public codecvt_base {
public:
    explicit codecvt(size_t refs = 0);
    result out(int& state, const wchar_t* from, const wchar_t* from_end, const wchar_t*& from_next, char* to, char* to_end,
               char*& to_next) const {
        return do_out(state, from, from_end, from_next, to, to_end, to_next);
    }
    result in(int& state, const char* from, const char* from_end, const char*& from_next, wchar_t* to, wchar_t* to_end,
              wchar_t*& to_next) const {
        return do_in(state, from, from_end, from_next, to, to_end, to_next);
    }
    result unshift(int& state, char* to, char* to_end, char*& to_next) const {
        return do_unshift(state, to, to_end, to_next);
    }
    int length(int& state, const char* from, const char* end, size_t max) const {
        return do_length(state, from, end, max);
    }
    bool always_noconv() const throw() { return do_always_noconv(); }
    int encoding() const throw() { return do_encoding(); }
    int max_length() const throw() { return do_max_length(); }

    static locale::id id;

protected:
    virtual ~codecvt();
    virtual result do_out(int& state, const wchar_t* from, const wchar_t* from_end, const wchar_t*& from_next,
                          char* to, char* to_end, char*& to_next) const;
    virtual result do_in(int& state, const char* from, const char* from_end, const char*& from_next, wchar_t* to,
                         wchar_t* to_end, wchar_t*& to_next) const;
    virtual result do_unshift(int& state, char* to, char* to_end, char*& to_next) const {
        to_next = to;
        return noconv;
    }
    virtual int do_encoding() const throw() { return 2; }
    virtual bool do_always_noconv() const throw() { return true; }
    virtual int do_length(int& state, const char* from, const char* end, size_t max) const;
    virtual int do_max_length() const throw() { return 2; }
};

template <class C, class T = char_traits<C> >
class basic_streambuf {
public:
    typedef C char_type;
    typedef typename T::int_type int_type;

    virtual ~basic_streambuf() {}
    locale getloc() const { return loc_; }
    basic_streambuf* pubsetbuf(char_type* s, streamsize n) { return setbuf(s, n); }
    int pubsync() { return sync(); }
    int_type sbumpc() { return gptr_ < egptr_ ? T::to_int_type(*gptr_++) : uflow(); }
    int_type sputc(char_type c) {
        if (pptr_ < epptr_) {
            char_type* p = pptr_;
            *p = c;
            pptr_ = p + 1;
            return T::to_int_type(*p);
        }
        return overflow(T::to_int_type(c));
    }

protected:
    basic_streambuf() : eback_(0), gptr_(0), egptr_(0), pbase_(0), pptr_(0), epptr_(0) {}

    char_type* eback() const { return eback_; }
    char_type* gptr() const { return gptr_; }
    char_type* egptr() const { return egptr_; }

    void setg(char_type* gbeg, char_type* gnext, char_type* gend) {
        eback_ = gbeg;
        gptr_ = gnext;
        egptr_ = gend;
    }
    void setp(char_type* pbeg, char_type* pend) {
        pbase_ = pptr_ = pbeg;
        epptr_ = pend;
    }

    virtual void imbue(const locale& loc);
    virtual basic_streambuf* setbuf(char_type* s, streamsize n);
    virtual fpos<mbstate_t> seekoff(streamoff off, ios_base::seekdir way, ios_base::openmode which);
    virtual fpos<mbstate_t> seekpos(fpos<mbstate_t> sp, ios_base::openmode which);
    virtual int sync();
    virtual streamsize showmanyc();
    virtual streamsize xsgetn(char_type* s, streamsize n);
    virtual int_type underflow();
    virtual int_type uflow();
    virtual int_type pbackfail(int_type c);
    virtual streamsize xsputn(const char_type* s, streamsize n);
    virtual int_type overflow(int_type c);

    char_type* eback_; // 0x04
    char_type* gptr_;  // 0x08
    char_type* egptr_; // 0x0C
    char_type* pbase_; // 0x10
    char_type* pptr_;  // 0x14
    char_type* epptr_; // 0x18
    locale loc_;       // 0x1C
};

template <class C, class T>
void basic_streambuf<C, T>::imbue(const locale& loc) {}

template <class C, class T>
basic_streambuf<C, T>* basic_streambuf<C, T>::setbuf(char_type* s, streamsize n) {
    return this;
}

template <class C, class T>
fpos<mbstate_t> basic_streambuf<C, T>::seekoff(streamoff off, ios_base::seekdir way, ios_base::openmode which) {
    return -1;
}

template <class C, class T>
fpos<mbstate_t> basic_streambuf<C, T>::seekpos(fpos<mbstate_t> sp, ios_base::openmode which) {
    return -1;
}

template <class C, class T>
streamsize basic_streambuf<C, T>::xsgetn(char_type* s, streamsize n) {
    streamsize num = std::min(n, streamsize(egptr_ - gptr_));
    if (num > 0) {
        T::copy(s, gptr_, num);
        s += num;
        gptr_ += num;
        n -= num;
    }
    for (; n > 0; ++num, ++s, --n) {
        int_type c = sbumpc();
        if (T::eq_int_type(c, T::eof())) {
            break;
        }
        *s = T::to_char_type(c);
    }
    return num;
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::uflow() {
    return T::eq_int_type(underflow(), T::eof()) ? T::eof() : T::to_int_type(*gptr_++);
}

template <class C, class T>
streamsize basic_streambuf<C, T>::xsputn(const char_type* s, streamsize n) {
    streamsize num = std::min(n, streamsize(epptr_ - pptr_));
    if (num > 0) {
        T::copy(pptr_, s, num);
        s += num;
        pptr_ += num;
        n -= num;
    }
    while (n > 0) {
        if (T::eq_int_type(sputc(*s++), T::eof())) {
            break;
        }
        ++num;
        --n;
    }
    return num;
}

template <class C, class T>
int basic_streambuf<C, T>::sync() {
    return 0;
}

template <class C, class T>
streamsize basic_streambuf<C, T>::showmanyc() {
    return 0;
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::underflow() {
    return T::eof();
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::pbackfail(int_type c) {
    return T::eof();
}

template <class C, class T>
typename basic_streambuf<C, T>::int_type basic_streambuf<C, T>::overflow(int_type c) {
    return T::eof();
}

// inferred: declared in this order and with sentry::~sentry and __set_cvt_unk where they are: the weak copies of the
// iostream unit follow it (0x8068C4E0-0x80691E50)
template <class C, class T>
class basic_istream;
template <class C, class T>
class basic_ostream;

template <class C, class T = char_traits<C> >
class basic_ios : public ios_base {
public:
    typedef C char_type;

    virtual ~basic_ios() {}
    basic_streambuf<C, T>* rdbuf() const { return (basic_streambuf<C, T>*)rdbuf_; }
    basic_ostream<C, T>* tie() const { return tie_; }
    basic_ostream<C, T>* tie(basic_ostream<C, T>* tiestr) {
        basic_ostream<C, T>* old = tie_;
        tie_ = tiestr;
        return old;
    }

protected:
    basic_ios() {}
    void init(basic_streambuf<C, T>* sb) {
        ios_base::init(sb);
        tie_ = 0;
        fill_ = widen(' ');
    }

public:
    char_type widen(char c) const { return use_facet<ctype<C> >(getloc()).widen(c); }

protected:

    basic_ostream<C, T>* tie_; // 0x34
    char_type fill_;           // 0x38
};

template <class C, class T = char_traits<C> >
class basic_istream : virtual public basic_ios<C, T> {
    // inferred: declared before the first virtual function (0x04, vtable pointer at 0x08: ~Init 0x8068BC30)
    streamsize gcount_;

public:
    explicit basic_istream(basic_streambuf<C, T>* sb);
    virtual ~basic_istream() {}
};

template <class C, class T = char_traits<C> >
class basic_ostream : virtual public basic_ios<C, T> {
public:
    // inferred: two flags and the stream (0x8069194C, wchar_t); the flag at 0x01 is set by flush so that the
    // destructor does not flush again
    class sentry {
    public:
        explicit sentry(basic_ostream& os);
        ~sentry();
        operator bool() const { return ok_; }

        bool ok_;
        bool flushing_;
        basic_ostream& os_;
    };

    explicit basic_ostream(basic_streambuf<C, T>* sb);
    virtual ~basic_ostream() {}
    basic_ostream& flush();
};

template <class C, class T>
basic_ostream<C, T>::sentry::sentry(basic_ostream& os) : ok_(false), flushing_(false), os_(os) {
    try {
        if (os_.good()) {
            if (os_.tie()) {
                os_.tie()->flush();
            }
            if (os_.good()) {
                ok_ = true;
            } else {
                os_.setstate(ios_base::failbit);
            }
        } else {
            os_.setstate(ios_base::failbit);
        }
    } catch (...) {
        if ((os_.rdstate() & ios_base::failbit) == 0) {
            os_.__setstate_nothrow_unk(ios_base::badbit);
        }
        if (os_.exceptions() & os_.rdstate()) {
            throw;
        }
    }
}

template <class C, class T>
basic_ostream<C, T>::sentry::~sentry() {
    if (!os_.fail() && (os_.flags() & ios_base::unitbuf) && !flushing_) {
        os_.flush();
    }
}

template <class C, class T>
basic_ostream<C, T>& basic_ostream<C, T>::flush() {
    sentry s(*this);
    s.flushing_ = true;
    if (this->rdbuf()) {
        bool failed = false;
        try {
            if (this->rdbuf()->pubsync() == -1) {
                failed = true;
            }
        } catch (...) {
            this->__setstate_nothrow_unk(ios_base::badbit);
            if (this->exceptions() & ios_base::badbit) {
                throw;
            }
        }
        if (failed) {
            this->setstate(ios_base::badbit);
        }
    }
    return *this;
}

template <class C, class T>
basic_istream<C, T>::basic_istream(basic_streambuf<C, T>* sb) : gcount_(0) {
    this->init(sb);
}

template <class C, class T>
basic_ostream<C, T>::basic_ostream(basic_streambuf<C, T>* sb) {
    this->init(sb);
}

typedef basic_istream<char> istream;
typedef basic_ostream<char> ostream;
typedef basic_istream<wchar_t> wistream;
typedef basic_ostream<wchar_t> wostream;

} // namespace std

namespace Metrowerks {

template <class C, class T = std::char_traits<C> >
class bufferedbuf : public std::basic_streambuf<C, T> {
public:
    typedef std::basic_streambuf<C, T> base;
    typedef typename T::int_type int_type;
    typedef std::codecvt<C, char, std::mbstate_t> cvt;

    bufferedbuf()
        : buf_size_(0), buffer_(0), state_(0), unshift_(false), buffered_(false), owns_buffer_(false), m4C_(false) {
        this->setg(0, 0, 0);
        this->setp(0, 0);
        ext_beg_ = ext_next_ = ext_end_ = 0;
        __set_cvt_unk(this->getloc());
        this->setbuf(0, 0);
    }
    // inferred: not inline (the original instantiates it after the constructors, 0x8068D0B8, and that orders the pool)
    virtual ~bufferedbuf();

protected:
    virtual std::streamsize showmanyc();
    virtual int_type underflow();
    virtual int_type pbackfail(int_type c);
    virtual int_type overflow(int_type c);
    virtual base* setbuf(C* s, std::streamsize n);
    virtual std::fpos<std::mbstate_t> seekoff(std::streamoff off, std::ios_base::seekdir way, std::ios_base::openmode which);
    virtual std::fpos<std::mbstate_t> seekpos(std::fpos<std::mbstate_t> sp, std::ios_base::openmode which);
    virtual int sync();
    virtual void imbue(const std::locale& loc);
    virtual std::streamsize write(const char* s, std::streamsize n) = 0;
    virtual std::streamsize read(char* s, std::streamsize n) = 0;
    virtual std::streamoff seek(std::streamoff off, int whence) = 0;

    // inferred: caches the codecvt facet of loc and its properties (inlined in the constructor and imbue)
    void __set_cvt_unk(const std::locale& loc) {
        a_codecvt_ = &std::use_facet<cvt>(loc);
        always_noconv_ = a_codecvt_->always_noconv();
        encoding_ = a_codecvt_->encoding();
        max_length_ = a_codecvt_->max_length();
    }
    int flush_put();
    int empty_get();
    std::streamsize fill_get();
    // inferred: sets up the get and put areas over the buffer (inlined in setbuf)
    void __init_areas_unk() {
        this->setg(0, 0, 0);
        C* b = buffer_;
        if (!always_noconv_) {
            ++b;
            if (max_length_ > (int)sizeof(C)) {
                b += buf_size_ - buf_size_ * sizeof(C) / max_length_;
            }
        }
        if (buffered_) {
            this->setp(b, buffer_ + buf_size_ - 1);
        } else {
            this->setp(b, b);
        }
        ext_beg_ = ext_next_ = (char*)buffer_;
        ext_end_ = (char*)(buffer_ + buf_size_);
    }
    // inferred: sets up an empty get area (inlined in underflow and imbue)
    void __init_get_unk() {
        C* p = buffer_;
        this->setp(0, 0);
        this->setg(p, p, p);
        ext_beg_ = ext_next_ = ext_end_ = (char*)(p + buf_size_);
        if (!always_noconv_) {
            ext_beg_ -= (buf_size_ - 1) * __ext_width_unk();
        }
    }
    // inferred: external bytes per character
    int __ext_width_unk() const { return encoding_ <= 0 ? 1 : (encoding_ > (int)sizeof(C) ? (int)sizeof(C) : encoding_); }
    // inferred: writes [ext_beg_, ext_next_) to the device
    int __write_ext_unk() {
        while (ext_beg_ < ext_next_) {
            std::streamsize n = write(ext_beg_, ext_next_ - ext_beg_);
            if (n <= 0) {
                return -1;
            }
            ext_beg_ += n;
        }
        return 0;
    }

    static std::size_t __min_size_unk;

    std::size_t buf_size_; // 0x24
    C* buffer_;            // 0x28
    char* ext_beg_;        // 0x2C: converted characters not written yet
    char* ext_next_;       // 0x30
    char* ext_end_;        // 0x34
    std::mbstate_t state_; // 0x38
    int max_length_;       // 0x3C
    int encoding_;         // 0x40
    const cvt* a_codecvt_; // 0x44
    bool unshift_;         // 0x48: the encoding has a state (encoding() < 0)
    bool always_noconv_;   // 0x49
    bool buffered_;        // 0x4A
    bool owns_buffer_;     // 0x4B
    bool m4C_;             // 0x4C
    bool text_mode_unk_;   // 0x4D: inferred: counts '\n' as two characters when seeking back
};

template <class C, class T = std::char_traits<C> >
class console_inputbuf : public std::basic_streambuf<C, T> {
public:
    typedef typename T::int_type int_type;
    typedef std::codecvt<C, char, std::mbstate_t> cvt;

    explicit console_inputbuf(_FILE* file);
    virtual ~console_inputbuf() {}

protected:
    virtual std::streamsize showmanyc();
    virtual int_type underflow();
    virtual int_type uflow();
    virtual int_type pbackfail(int_type c);
    virtual std::basic_streambuf<C, T>* setbuf(C* s, std::streamsize n);
    virtual int sync();
    virtual void imbue(const std::locale& loc);

    // inferred: converts the external characters back and pushes them back into the FILE
    int __unget_unk(C ch) {
        C c = ch;
        char* to_next;
        const C* from_next;
        char buf[12];
        char* p;
        std::size_t n;
        switch (a_codecvt_->out(state_, &c, &c + 1, from_next, buf, buf + 12, to_next)) {
        case std::codecvt_base::partial:
        case std::codecvt_base::error:
            return -1;
        case std::codecvt_base::noconv:
            n = sizeof(C);
            memcpy(buf, &c, n);
            break;
        case std::codecvt_base::ok:
            n = to_next - buf;
            break;
        }
        p = buf;
        for (std::size_t i = 0; i < n; ++p, ++i) {
            if (ungetc(*p, file_) == -1) {
                return -1;
            }
        }
        return 0;
    }
    // inferred: the same for the path without the saved character (the order of its locals and the level more come
    // from the registers and the stack of the second loop of pbackfail, 0x8068ECF4)
    int __unget_plain_unk(C ch) {
        C c = ch;
        char* p;
        char buf[12];
        const C* from_next;
        char* to_next;
        std::size_t i;
        std::size_t n;
        switch (a_codecvt_->out(state_, &c, &c + 1, from_next, buf, buf + 12, to_next)) {
        case std::codecvt_base::partial:
        case std::codecvt_base::error:
            return -1;
        case std::codecvt_base::noconv:
            n = sizeof(C);
            memcpy(buf, &c, n);
            break;
        case std::codecvt_base::ok:
            n = to_next - buf;
            break;
        }
        p = buf;
        for (i = 0; i < n; ++p, ++i) {
            if (ungetc(*p, file_) == -1) {
                return -1;
            }
        }
        return 0;
    }
    int __unget_char_unk(C ch) {
        return __unget_plain_unk(ch);
    }
    int_type __get_char_unk(bool consume);
    // inferred: caches the codecvt facet of loc and its properties (constructor and imbue); not inline (its literal is in @stringBase0)
    void __set_cvt_unk(const std::locale& loc);
    static int __min_len_unk;

    _FILE* file_;           // 0x24
    std::mbstate_t state_;  // 0x28
    const cvt* a_codecvt_;  // 0x2C
    int encoding_;          // 0x30
    C saved_;               // 0x34
    bool always_noconv_;    // 0x35
    bool buffered_;         // 0x36
    bool has_saved_;        // 0x37
    bool can_putback_;      // 0x38
};

template <class C, class T = std::char_traits<C> >
class console_outputbuf : public bufferedbuf<C, T> {
public:
    explicit console_outputbuf(_FILE* file);
    virtual ~console_outputbuf() {}

protected:
    virtual int sync();
    virtual std::streamsize write(const char* s, std::streamsize n);
    virtual std::streamsize read(char* s, std::streamsize n);
    virtual std::streamoff seek(std::streamoff off, int whence);

    _FILE* file_; // 0x50
};

template <class C, class T>
int console_outputbuf<C, T>::sync() {
    int r = bufferedbuf<C, T>::sync();
    if (r >= 0) {
        r = fflush(file_);
    }
    return r;
}

template <class C, class T>
std::streamsize console_outputbuf<C, T>::write(const char* s, std::streamsize n) {
    return fwrite(s, 1, n, file_);
}

template <class C, class T>
std::streamsize console_outputbuf<C, T>::read(char* s, std::streamsize n) {
    return -1;
}

template <class C, class T>
std::streamoff console_outputbuf<C, T>::seek(std::streamoff off, int whence) {
    return -1;
}

template <class C, class T>
bufferedbuf<C, T>::~bufferedbuf() {
    if (owns_buffer_) {
        delete[] buffer_;
    }
}

// inferred: 16 (0x8087EC24 char, 0x8087EC20 wchar_t)
template <class C, class T>
std::size_t bufferedbuf<C, T>::__min_size_unk = 16;

template <class C, class T>
typename bufferedbuf<C, T>::base* bufferedbuf<C, T>::setbuf(C* s, std::streamsize n) {
    bool had_put = this->pptr_ != 0;
    if (this->sync() < 0) {
        return 0;
    }
    this->setg(0, 0, 0);
    this->setp(0, 0);
    ext_beg_ = ext_next_ = ext_end_ = 0;
    if (s == 0) {
        if (owns_buffer_) {
            delete[] buffer_;
        }
        buffer_ = 0;
        buf_size_ = std::max(std::max(2 * max_length_ / sizeof(C), (std::size_t)n), __min_size_unk);
        buffer_ = new C[buf_size_];
        owns_buffer_ = true;
        buffered_ = n != 0;
    } else {
        if (n < 2 * max_length_ / (std::streamsize)sizeof(C)) {
            return 0;
        }
        if (owns_buffer_) {
            delete[] buffer_;
        }
        buffer_ = s;
        buf_size_ = n;
        owns_buffer_ = false;
        buffered_ = true;
    }
    if (buffered_ && had_put) {
        __init_areas_unk();
    }
    return this;
}

template <class C, class T>
int bufferedbuf<C, T>::flush_put() {
    if (always_noconv_) {
        ext_next_ = (char*)this->pptr_;
        if (__write_ext_unk() == -1) {
            return -1;
        }
    } else {
        const C* from_next;
        for (const C* from = this->pbase_; from < this->pptr_; from = from_next) {
            switch (a_codecvt_->out(state_, from, this->pptr_, from_next, ext_beg_, (char*)(this->pptr_ - 1), ext_next_)) {
            case std::codecvt_base::error:
                return -1;
            case std::codecvt_base::noconv:
                ext_beg_ = (char*)from;
                ext_next_ = (char*)this->pptr_;
                from_next = this->pptr_;
            case std::codecvt_base::ok:
                if (unshift_ && ext_next_ < ext_end_) {
                    switch (a_codecvt_->unshift(state_, ext_next_, ext_end_, ext_next_)) {
                    case std::codecvt_base::error:
                        return -1;
                    case std::codecvt_base::noconv:
                    case std::codecvt_base::ok:
                        unshift_ = false;
                        break;
                    }
                }
            case std::codecvt_base::partial:
                if (__write_ext_unk() == -1) {
                    return -1;
                }
                ext_beg_ = ext_next_ = (char*)buffer_;
                break;
            }
        }
        if (unshift_) {
            std::codecvt_base::result r;
            do {
                r = a_codecvt_->unshift(state_, ext_beg_, ext_end_, ext_next_);
                switch (r) {
                case std::codecvt_base::error:
                    return -1;
                case std::codecvt_base::ok:
                case std::codecvt_base::partial:
                    if (__write_ext_unk() == -1) {
                        return -1;
                    }
                    break;
                }
            } while (r == std::codecvt_base::partial);
            unshift_ = false;
        }
    }
    if (buffered_) {
        __init_areas_unk();
    } else {
        this->setg(0, 0, 0);
        this->setp(0, 0);
        ext_beg_ = ext_next_ = ext_end_ = 0;
    }
    return 0;
}

// inferred: before the get area is dropped, the unread characters are converted again to know how many
// external characters to seek back
// inferred: the get area is reset through setg with the accessors (register of the last egptr_ store)
template <class C, class T>
int bufferedbuf<C, T>::empty_get() {
    if (encoding_ < 0 && this->gptr_ < this->egptr_) {
        return -1;
    }
    int off = ext_end_ - ext_next_;
    char* end = (char*)(buffer_ + buf_size_);
    ext_next_ = ext_end_ = end;
    C* e = this->egptr_;
    C* g = this->gptr_;
    if (g < e) {
        if (encoding_ == 0) {
            const C* from_next = (C*)end - (e - g);
            char* to_end = (char*)from_next;
            memmove((void*)from_next, g, (e - g) * sizeof(C));
            char* to_next;
            std::codecvt_base::result r;
            do {
                r = a_codecvt_->out(state_, from_next, (C*)end, from_next, (char*)g, to_end, to_next);
                switch (r) {
                case std::codecvt_base::error:
                    return -1;
                case std::codecvt_base::noconv:
                    off += ((const C*)end - from_next) * sizeof(C);
                    break;
                case std::codecvt_base::partial:
                    if (to_next == (char*)g) {
                        return -1;
                    }
                    to_end = (char*)from_next;
                case std::codecvt_base::ok:
                    off += to_next - (char*)g;
                    break;
                }
            } while (r == std::codecvt_base::partial);
        } else {
            off += encoding_ * (e - g);
        }
    }
    if (off > 0) {
        if (text_mode_unk_) {
            for (C* p = this->gptr_; p < this->egptr_; ++p) {
                if (*p == C('\n')) {
                    ++off;
                }
            }
        }
        off = seek(-off, SEEK_CUR);
    }
    if (off < 0) {
        return -1;
    }
    this->setg(this->eback(), this->gptr(), this->gptr());
    return 0;
}

// inferred: the get area set through setg with the accessors and the external width in a local (registers)
template <class C, class T>
std::streamsize bufferedbuf<C, T>::fill_get() {
    std::streamsize n = this->gptr_ - this->eback_;
    if (n > 4) {
        n = 4;
        memmove(this->eback_, this->gptr_ - 4, 4 * sizeof(C));
        this->egptr_ = this->gptr_ = this->eback_ + 4;
    }
    if (always_noconv_) {
        std::streamsize r = read((char*)this->gptr_, (buf_size_ - n) * sizeof(C));
        if (r <= 0) {
            return r;
        }
        int odd = r % (int)sizeof(C);
        if (odd != 0) {
            if (seek(-odd, SEEK_CUR) < 0) {
                return -1;
            }
            r -= odd;
        }
        this->setg(this->eback(), this->gptr(), this->gptr() + r / sizeof(C));
    } else {
        int width = __ext_width_unk();
        ext_beg_ = (char*)(buffer_ + buf_size_) - width * (buf_size_ - (this->gptr_ - this->eback_) - 1);
        std::size_t k = 0;
        if (ext_next_ < ext_end_) {
            k = ext_end_ - ext_next_;
            memmove(ext_beg_, ext_next_, k);
        }
        ext_next_ = ext_beg_ + k;
        ext_end_ = (char*)(buffer_ + buf_size_);
        std::streamsize r = read(ext_next_, ext_end_ - ext_next_);
        ext_end_ = ext_next_;
        ext_next_ = ext_beg_;
        if (r <= 0) {
            return r;
        }
        ext_end_ += r;
        C* to_next;
        const char* from_next;
        std::codecvt_base::result res = a_codecvt_->in(state_, ext_beg_, ext_end_, from_next, this->gptr_,
                                                       buffer_ + buf_size_ - 1, to_next);
        ext_next_ = (char*)from_next;
        switch (res) {
        case std::codecvt_base::error:
            return -1;
        case std::codecvt_base::noconv:
            memmove(this->gptr_, ext_beg_, ext_end_ - ext_beg_);
            ext_next_ = ext_end_;
            to_next = this->gptr_ + (ext_end_ - ext_beg_) / sizeof(C);
        case std::codecvt_base::ok:
        case std::codecvt_base::partial:
            this->setg(this->eback(), this->gptr(), to_next);
            break;
        }
    }
    return this->egptr_ - this->gptr_;
}

template <class C, class T>
typename bufferedbuf<C, T>::int_type bufferedbuf<C, T>::underflow() {
    if (!m4C_) {
        return T::eof();
    }
    if (this->pptr_ != 0) {
        unshift_ = encoding_ < 0;
        if (flush_put() < 0) {
            return T::eof();
        }
        this->setp(0, 0);
    }
    if (this->gptr_ == 0) {
        __init_get_unk();
    }
    if (this->gptr_ >= this->egptr_ && fill_get() <= 0) {
        return T::eof();
    }
    return T::to_int_type(*this->gptr_);
}

template <class C, class T>
typename bufferedbuf<C, T>::int_type bufferedbuf<C, T>::overflow(int_type c) {
    if (!m4C_) {
        return T::eof();
    }
    if (this->gptr_ != 0) {
        if (empty_get() < 0) {
            return T::eof();
        }
        this->setg(0, 0, 0);
    }
    if (this->pptr_ == 0) {
        __init_areas_unk();
    }
    if (!T::eq_int_type(c, T::eof())) {
        *this->pptr_ = T::to_char_type(c);
        ++this->pptr_;
    }
    if (flush_put() < 0) {
        return T::eof();
    }
    return T::not_eof(c);
}

template <class C, class T>
std::fpos<std::mbstate_t> bufferedbuf<C, T>::seekoff(std::streamoff off, std::ios_base::seekdir way,
                                                     std::ios_base::openmode which) {
    if (!m4C_ || (which & (std::ios_base::in | std::ios_base::out)) == 0 || off != 0 && encoding_ <= 0) {
        return -1;
    }
    if (this->sync() < 0) {
        return -1;
    }
    int whence;
    switch (way) {
    case std::ios_base::beg:
        whence = SEEK_SET;
        break;
    case std::ios_base::cur:
        whence = SEEK_CUR;
        break;
    case std::ios_base::end:
        whence = SEEK_END;
        break;
    default:
        return -1;
    }
    std::streamoff pos = seek(off * (encoding_ > 0 ? encoding_ : 0), whence);
    if (pos < 0) {
        return -1;
    }
    return pos;
}

template <class C, class T>
std::fpos<std::mbstate_t> bufferedbuf<C, T>::seekpos(std::fpos<std::mbstate_t> sp, std::ios_base::openmode which) {
    if (!m4C_ || (which & (std::ios_base::in | std::ios_base::out)) == 0) {
        return -1;
    }
    if (this->sync() < 0) {
        return -1;
    }
    if (seek(sp, SEEK_SET) < 0) {
        return -1;
    }
    return sp;
}

template <class C, class T>
void bufferedbuf<C, T>::imbue(const std::locale& loc) {
    if (this->sync() < 0) {
        throw std::runtime_error("bufferedbuf::imbue failed");
    }
    __set_cvt_unk(loc);
    if (max_length_ <= 0 || max_length_ > buf_size_ * sizeof(C) / 2) {
        if (max_length_ > 0 && owns_buffer_) {
            this->setbuf(0, buffered_);
        } else {
            throw std::runtime_error("codecvt facet max_length is out of range");
        }
    }
    if (this->pptr_ != 0) {
        __init_areas_unk();
    } else if (this->gptr_ != 0) {
        __init_get_unk();
    }
}

template <class C, class T>
int bufferedbuf<C, T>::sync() {
    if (this->pptr_ != 0) {
        unshift_ = encoding_ < 0;
        if (flush_put() < 0) {
            return -1;
        }
    } else if (this->gptr_ != 0) {
        if (empty_get() < 0) {
            return -1;
        }
    }
    return 0;
}

template <class C, class T>
typename bufferedbuf<C, T>::int_type bufferedbuf<C, T>::pbackfail(int_type c) {
    if (!m4C_) {
        return T::eof();
    }
    if (this->gptr_ <= this->eback_) {
        return T::eof();
    }
    --this->gptr_;
    if (!T::eq_int_type(c, T::eof())) {
        *this->gptr_ = T::to_char_type(c);
    }
    return T::not_eof(c);
}

template <class C, class T>
std::streamsize bufferedbuf<C, T>::showmanyc() {
    return this->egptr_ - this->gptr_;
}

template <class C, class T>
void console_inputbuf<C, T>::__set_cvt_unk(const std::locale& loc) {
    a_codecvt_ = &std::use_facet<cvt>(loc);
    always_noconv_ = a_codecvt_->always_noconv();
    encoding_ = a_codecvt_->encoding();
if ((unsigned int)encoding_ > 12 || always_noconv_ && encoding_ != sizeof(C)) {
    throw std::runtime_error("console_inputbuf: bad encoding");
}
}

template <class C, class T>
console_inputbuf<C, T>::console_inputbuf(_FILE* file)
    : file_(file), state_(0), buffered_(false), has_saved_(false), can_putback_(false) {
    if (file_ == 0) {
        throw std::runtime_error("console_inputbuf constructor given null FILE*");
    }
    std::locale loc = this->getloc();
    __set_cvt_unk(loc);
}

template <class C, class T>
void console_inputbuf<C, T>::imbue(const std::locale& loc) {
    if (sync() < 0) {
        throw std::runtime_error("console_inputbuf::imbue failed");
    }
    __set_cvt_unk(loc);
}

template <class C, class T>
std::basic_streambuf<C, T>* console_inputbuf<C, T>::setbuf(C* s, std::streamsize n) {
    if (sync() < 0) {
        return 0;
    }
    buffered_ = s != 0 || n != 0;
    if (!buffered_) {
        can_putback_ = false;
    }
    return this;
}

// inferred: the byte pointer of the unget loop is declared before the count (registers of the loop)
template <class C, class T>
int console_inputbuf<C, T>::sync() {
    if (buffered_) {
        if (has_saved_) {
            if (__unget_unk(saved_) < 0) {
                return -1;
            }
        }
        has_saved_ = false;
    }
    return 0;
}

template <class C, class T>
std::streamsize console_inputbuf<C, T>::showmanyc() {
    std::streamsize n = has_saved_;
    if (encoding_ > 0) {
        n += (int)file_->buffer_len / encoding_;
    }
    return n;
}

template <class C, class T>
typename console_inputbuf<C, T>::int_type console_inputbuf<C, T>::underflow() {
    if (has_saved_) {
        return T::to_int_type(saved_);
    }
    int_type c = __get_char_unk(buffered_);
    bool save = buffered_ && !T::eq_int_type(c, T::eof());
    if (save) {
        saved_ = T::to_char_type(c);
        has_saved_ = true;
        can_putback_ = true;
    }
    return c;
}

template <class C, class T>
typename console_inputbuf<C, T>::int_type console_inputbuf<C, T>::uflow() {
    if (has_saved_) {
        has_saved_ = false;
        return T::to_int_type(saved_);
    }
    int_type c = __get_char_unk(true);
    bool save = buffered_ && !T::eq_int_type(c, T::eof());
    if (save) {
        saved_ = T::to_char_type(c);
        can_putback_ = true;
    }
    return c;
}

template <class C, class T>
typename console_inputbuf<C, T>::int_type console_inputbuf<C, T>::pbackfail(int_type c) {
    if (buffered_) {
        if (has_saved_) {
            if (T::eq_int_type(c, T::eof())) {
                return c;
            }
            if (__unget_unk(saved_) < 0) {
                return T::eof();
            }
            saved_ = T::to_char_type(c);
            can_putback_ = true;
        } else {
            if (!T::eq_int_type(c, T::eof())) {
                saved_ = T::to_char_type(c);
                can_putback_ = true;
            } else if (!can_putback_) {
                return T::eof();
            }
            has_saved_ = true;
        }
    } else {
        if (T::eq_int_type(c, T::eof())) {
            return c;
        }
        if (__unget_char_unk(T::to_char_type(c)) < 0) {
            return T::eof();
        }
    }
    return T::not_eof(c);
}

// inferred: reads one character (converting as many bytes as needed); if consume is false the bytes are
// pushed back into the FILE
template <class C, class T>
typename console_inputbuf<C, T>::int_type console_inputbuf<C, T>::__get_char_unk(bool consume) {
    C ch;
    const char* from_next;
    C* to_next;
    char buf[12];
    int len = std::max(__min_len_unk, encoding_);
    char* from_end = buf;
    for (int i = 0; i < len; ++i) {
        int c = getc(file_);
        if (c == -1) {
            return T::eof();
        }
        *from_end++ = c;
    }
    if (always_noconv_) {
        ch = *(C*)buf;
    } else {
        from_end = buf + len;
        int used = 0;
        std::codecvt_base::result r;
        do {
            r = a_codecvt_->in(state_, buf + used, from_end, from_next, &ch, &ch + 1, to_next);
            switch (r) {
            case std::codecvt_base::error:
                return T::eof();
            case std::codecvt_base::partial: {
                used = from_next - buf;
                if (len == 12) {
                    return T::eof();
                }
                int c = getc(file_);
                if (c == -1) {
                    return T::eof();
                }
                buf[len] = c;
                ++from_end;
                ++len;
                break;
            }
            case std::codecvt_base::noconv:
                ch = *(C*)buf;
                break;
            }
        } while (r == std::codecvt_base::partial);
    }
    if (!consume) {
        while (len > 0) {
            --len;
            if (ungetc(buf[len], file_) == -1) {
                return T::eof();
            }
        }
    }
    return T::to_int_type(ch);
}

// inferred: 1 (0x8087EC7C char, 0x8087EC78 wchar_t)
template <class C, class T>
int console_inputbuf<C, T>::__min_len_unk = 1;

template <class C, class T>
console_outputbuf<C, T>::console_outputbuf(_FILE* file) : file_(file) {
    this->text_mode_unk_ = false;
    this->m4C_ = true;
}

} // namespace Metrowerks

#endif
