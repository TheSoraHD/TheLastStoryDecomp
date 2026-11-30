#ifndef NW4R_UT_LINKLIST_GAME_H
#define NW4R_UT_LINKLIST_GAME_H

// nw4r::ut::LinkList as used by the game area (layout as libs/nw4r/include/nw4r/ut/ut_LinkList.h;
// only the members used by atn/Sound3dEngine.cpp, atn/Sound3dListener.cpp and atn/AudioDevice.cpp).
// LinkListImpl::Insert/Erase return an iterator in NW4R; the result is unused here and the mangled
// names do not include it.

namespace nw4r {
namespace db {
void Panic(const char* file, int line, const char* fmt, ...);
} // namespace db

namespace ut {
struct LinkListNode {
    LinkListNode* mNext;
    LinkListNode* mPrev;
};

namespace detail {
class LinkListImpl {
public:
    class Iterator {
    public:
        explicit Iterator(LinkListNode* p) : mPointer(p) {}
        LinkListNode* operator->() const { return mPointer; }
        friend bool operator==(Iterator a, Iterator b) { return a.mPointer == b.mPointer; }

        LinkListNode* mPointer;
    };
    class ConstIterator {
    public:
        ConstIterator(Iterator it) : mPointer(it.mPointer) {}
        ConstIterator& operator++() {
            mPointer = mPointer->mNext;
            return *this;
        }
        const LinkListNode* operator->() const { return mPointer; }
        friend bool operator==(ConstIterator a, ConstIterator b) { return a.mPointer == b.mPointer; }

        const LinkListNode* mPointer;
    };

    ~LinkListImpl();
    Iterator GetBeginIter() { return Iterator(mEndNode.mNext); }
    Iterator GetEndIter() { return Iterator(&mEndNode); }
    unsigned long GetSize() const { return mSize; }
    void Insert(Iterator it, LinkListNode* p);
    void Erase(LinkListNode* p);

    unsigned long mSize; // u32 of NW4R
    LinkListNode mEndNode;
};
} // namespace detail

// inferred: ut::LinkList<T, Ofs> with the NW4R pointer asserts (LinkList.h lines 0x1BF and 0x242)
template <typename T, int Ofs>
class LinkList : public detail::LinkListImpl {
public:
    class Iterator {
    public:
        explicit Iterator(detail::LinkListImpl::Iterator it) : it_(it) {}
        detail::LinkListImpl::Iterator it_;
    };
    class ConstIterator {
    public:
        ConstIterator(Iterator it) : it_(it.it_) {}
        const T& operator*() const {
            const T* p = this->operator->();
            if (p == 0) {
                db::Panic("LinkList.h", 0x1BF, "NW4R:Pointer must not be NULL (p)");
            }
            return *p;
        }
        const T* operator->() const { return GetPointerFromNode(it_.operator->()); }
        ConstIterator& operator++() {
            ++it_;
            return *this;
        }
        friend bool operator==(ConstIterator a, ConstIterator b) { return a.it_ == b.it_; }
        friend bool operator!=(ConstIterator a, ConstIterator b) { return !(a == b); }

        detail::LinkListImpl::ConstIterator it_;
    };

    ~LinkList() {}

    static const T* GetPointerFromNode(const LinkListNode* p) {
        if (p == 0) {
            db::Panic("LinkList.h", 0x242, "NW4R:Pointer must not be NULL (p)");
        }
        return reinterpret_cast<const T*>(reinterpret_cast<const unsigned char*>(p) - Ofs);
    }

    Iterator GetBeginIter() { return Iterator(detail::LinkListImpl::GetBeginIter()); }
    Iterator GetEndIter() { return Iterator(detail::LinkListImpl::GetEndIter()); }
    ConstIterator GetBeginIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetBeginIter()); }
    ConstIterator GetEndIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetEndIter()); }
};
} // namespace ut
} // namespace nw4r

#endif
