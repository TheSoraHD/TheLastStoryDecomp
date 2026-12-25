#include "atn/WordWrap_unk.h"
#include "game/LibraryTask.h"
#include "game/MenuCommonTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_Data.h"
#include "atn/Font_unk.h"
#include "game/GameTask.h"
#include "atn/Keyboard.h"
#include "atn/LoadHandle.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "std/string_substr.h"
#include "atn/D2A_TaskInstanceC.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" char* strcat(char* dst, const char* src);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);

extern "C" void fn_804A39EC(atn::D2A_Task* anime, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3A68(MenuLayout_unk* layout, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int arg4, int sound);
extern "C" void fn_804A4930(MenuLayout_unk* layout, int pos, int count, int page);
extern "C" void fn_800C3094(const char* group); // inferred: loads a sound group
extern "C" void fn_800C3124(const char* group); // inferred: releases a sound group
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume); // inferred: plays a sound
extern "C" atn::SoundRef fn_80117228(int id);
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
extern "C" void fn_800D2338(atn::Task* task); // inferred: deletes the task
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" int fn_800DC1DC(const wchar_t* s); // inferred: wide string to int
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2); // inferred: width

// inferred: event flags of the field
extern "C" GameTask* lbl_8087F430;


// inferred: parameters of the text (debug menu "Library"; .sdata of this unit, values of the original)
extern "C" float lbl_8087E030 = 14.0f; // FontW
extern "C" float lbl_8087E034 = 12.0f; // FontH
extern "C" float lbl_8087E038 = 215.0f; // FontWindowW
extern "C" int lbl_8087E03C = 19;   // LineNum
extern "C" float lbl_8087E040 = 2.0f; // LineSpace

static const char* const sSeTable[] = {"SE_EV1605_001", "SE_EV1605_003", "SE_EV1605_002"};

static inline void SetLayoutValue_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
inline void SetLayoutValueAt_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
static inline void SetLayoutText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
// inferred: layout of a task through two accessors (the layout is allocated after the text); names invented
static inline atn::D2A_Layout_unk* LayoutOf1_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(atn::D2A_Task* task) {
    return LayoutOf1_unk(&task->mData);
}
inline bool IsEnd_unk(atn::D2A_Task* task) {
    float last = task->mData.mEndFrame;
    return task->mFrame >= last;
}
static inline atn::D2A_DrawRect GetPanePos_unk(atn::D2A_Task* task, const char* name) {
    return task->fn_801F4E8C(fn_800DC6B4(name));
}

LibraryTask* LibraryTask::sInstance;

LibraryTask* LibraryTask::fn_80468F54(atn::Task* parent) {
    if (sInstance == 0) {
        sInstance = new ((MemoryTag)1, "", "", 0) LibraryTask(parent);
    }
    return sInstance;
}

// inferred: creates one item of the list from its path (the path is an argument, so it gets its register
// before the offset of the loop, as game/SelectMember)
static inline MenuLayout_unk* NewItem_unk(LibraryTask* self, const char* path) {
    return D2A_TaskInstance32_unk::Create(self, path);
}

LibraryTask::LibraryTask(atn::Task* parent) : atn::Task(parent), mPrevState(2), mState(2), mCursor(0), mTop(0),
    mBook(0) {
    m50 = fn_801F3FF8(this, "/data/d2anime/library_logo.d2a", 0);
    m50->fn_800D246C(1);
    m54 = fn_801F3FF8(this, "/data/d2anime/library_list_base.d2a", 0);
    m54->fn_800D246C(1);
    for (int i = 0; i < 10; i++) {
        MenuLayout_unk* item = NewItem_unk(this, "/data/d2anime/library_list.d2a");
        m58[i] = item;
        item->fn_800D246C(1);
    }
    m84 = fn_801F3FF8(this, "/data/d2anime/library_arrow_l.d2a", 0);
    m84->fn_800D246C(1);
    m88 = fn_801F3FF8(this, "/data/d2anime/library_arrow_r.d2a", 0);
    m88->fn_800D246C(1);
    m80 = D2A_TaskInstance32_unk::Create(this, "scroll_bar.d2a");
    m80->fn_800D246C(1);
    mFile.vf0C("database/library/book_table_xx.u16");
    fn_800C3094("GROUP_EV1605");
}

LibraryTask::~LibraryTask() {
    if (sInstance != 0) {
        sInstance = 0;
    }
    fn_800C3124("GROUP_EV1605");
}

int LibraryTask::vf0C() {
    if (mFile.fn_80473F50()) {
        return 0;
    }
    if (!fn_800D3FA4()) {
        return 0;
    }
    fn_80469D60(mFile.fn_80470580(), mFile.fn_8047059C(), 0);
    fn_804A39EC(m50, 1, 0, 0.0f, 1.0f);
    m50->mFlags |= 4;
    fn_804A39EC(m54, 1, 0, 0.0f, 1.0f);
    fn_804A39EC(m84, 1, 0, 0.0f, -1.0f);
    fn_804A39EC(m88, 1, 0, 0.0f, -1.0f);
    fn_804A3A68(m80, 1, 0, 0.0f, 1.0f);
    m54->mFlags |= 4;
    for (int i = 0; i < 10; i++) {
        fn_804A3A68(m58[i], 1, 0, 0.0f, 1.0f);
        m58[i]->mFlags |= 4;
    }
    atn::MindowsFolder* menu = mMenu.Load("Library");
    menu->fn_8008771C("FontW", &lbl_8087E030, -1000.0f, 1000.0f, 0.1f, 0, 0);
    menu->fn_8008771C("FontH", &lbl_8087E034, -1000.0f, 1000.0f, 0.1f, 0, 0);
    menu->fn_8008771C("FontWindowW", &lbl_8087E038, -1000.0f, 1000.0f, 0.1f, 0, 0);
    menu->fn_800874C8("LineNum", &lbl_8087E03C, 0, 10000, 1, 0, 0);
    menu->fn_8008771C("LineSpace", &lbl_8087E040, -1000.0f, 1000.0f, 0.1f, 0, 0);
    return 1;
}

void LibraryTask::vf10() {
    atn::Keyboard* keyboard = atn::Keyboard::Order();
    if (keyboard != 0) {
        if (keyboard->Press(atn::Keyboard::PORT0_unk, 0x34)) {
            fn_80469D60(mFile.fn_80470580(), mFile.fn_8047059C(), 1);
        }
    }
    switch (mState) {
    case 2: {
        fn_804A4494(&mCursor, &mTop, mBooks.size(), 10, 1, 3);
        void* pad = lbl_8087EF70;
        if (fn_800A555C(pad, 0, 4)) {
            fn_800C31F4(sSeTable[0], 0, -1, 1.0f);
            vf1C(3);
        } else if (fn_800A555C(pad, 0, 5)) {
            fn_80117228(2);
            vf1C(1);
        }
        break;
    }
    case 3:
        if (mBook == 0 || mBook->mState == 5) {
            if (mBook != 0) {
                fn_800D2338(mBook);
                mBook = 0;
            }
            vf1C(2);
        }
        break;
    }
}

// inferred: flash of the two arrows of the book; name invented
static inline void SetFlashes_unk(atn::D2A_Task*& left, atn::D2A_Task*& right, int l, int r) {
        if (l > 7) {
            SetLayoutValue_unk(LayoutOf_unk(left), "flash", (10 - l) / 3.0f);
        } else if (l < 3) {
            SetLayoutValue_unk(LayoutOf_unk(left), "flash", l / 3.0f);
        } else {
            SetLayoutValue_unk(LayoutOf_unk(left), "flash", 1.0f);
        }
        if (r > 7) {
            SetLayoutValue_unk(LayoutOf_unk(right), "flash", (10 - r) / 3.0f);
        } else if (r < 3) {
            SetLayoutValue_unk(LayoutOf_unk(right), "flash", r / 3.0f);
        } else {
            SetLayoutValue_unk(LayoutOf_unk(right), "flash", 1.0f);
        }
}
void LibraryTask::vf14() {
    m50->mFlags |= 4;
    m54->mFlags |= 4;
    for (int i = 0; i < 10; i++) {
        m58[i]->mFlags |= 4;
    }
    m80->mFlags |= 4;
    m84->mSpeed = -2.0f;
    m88->mSpeed = -2.0f;
    if (mBook != 0) {
        SetFlashes_unk(m84, m88, mBook->mFlashL, mBook->mFlashR);
    } else {
        SetLayoutValue_unk(LayoutOf_unk(m84), "flash", 0.0f);
        SetLayoutValue_unk(LayoutOf_unk(m88), "flash", 0.0f);
    }
    switch (mState) {
    case 2:
        fn_80469AB8();
        break;
    case 3:
        fn_80469C64();
        break;
    }
}

void LibraryTask::vf1C(int state) {
    mPrevState = mState;
    mState = state;
    switch (state) {
    case 1:
        if (lbl_8087F430 != 0) {
            lbl_8087F430->fn_8036EA3C();
        }
        break;
    case 3:
        if (mCursor < (int)mBooks.size()) {
            LibraryBook_unk* book = &mBooks[mCursor];
            if (mBook != 0) {
                fn_800D2338(mBook);
                mBook = 0;
            }
            mBook = new ((MemoryTag)1, "", "", 0) BookTask(this, book->mName, book->mTitle);
            if (lbl_8087F430->fn_80370174(book->mId) == 1) {
                lbl_8087F430->fn_80370320(book->mId, 2, 0);
            }
        } else {
            vf1C(2);
        }
        break;
    }
}

void LibraryTask::fn_80469AB8() {
    m50->mFlags &= ~4;
    fn_8046A20C();
    int cursor = mCursor;
    if (mBooks.size() != 0) {
        if (IsEnd_unk(m50)) {
            char name[0x40];
            sprintf(name, "list_cursor%d", cursor - mTop + 1);
            atn::D2A_DrawRect rect = GetPanePos_unk(m54, name);
            (MenuCommonTask::sInstance)->fn_804A55FC(m58[mCursor - mTop], 0, &rect, 0);
        }
        atn::D2A_DrawRect pos = GetPanePos_unk(m54, "sb_null");
        m80->SetValues1_unk("basePos", *(atn::D2A_DrawRect*)&pos);
        m80->SetValue0_unk("s_hightMax", 250.0f);
        m80->mFlags &= ~4;
        fn_804A4930(m80, mTop, mBooks.size(), 10);
    }
    m50->mSpeed = 1.0f;
    for (int i = 0; i < 10; i++) {
        m58[i]->mSpeed = 1.0f;
    }
}

void LibraryTask::fn_80469C64() {
    m50->mFlags &= ~4;
    fn_8046A20C();
    m50->mSpeed = -1.0f;
    for (int i = 0; i < 10; i++) {
        m58[i]->mSpeed = -1.0f;
    }
    BookTask* book = mBook;
    if (book != 0) {
        if (!book->IsBusy_unk()) {
            int count = book->mPages.mSize;
            int page = book->mPage;
            if (page < count - 1) {
                m88->mSpeed = 2.0f;
            }
            if (page > 0) {
                m84->mSpeed = 2.0f;
            }
        }
    }
}

// inferred: temporary buffer of the reallocation of mBooks (std::__vec_split_unk, without its destructor)
struct LibraryBookBuf_unk {
    LibraryBookBuf_unk(void* alloc) : mData(0), mSize(0), mCap(0), mAlloc(alloc), mStart(0) {}
    LibraryBook_unk* begin() { return mData + mStart; }
    void Append_unk(unsigned int n, const LibraryBook_unk& x) {
        for (; n != 0; n--) {
            begin()[mSize] = x;
            mSize++;
        }
    }
    void PushFrontOne_unk(LibraryBook_unk* first, LibraryBook_unk* last) {
        LibraryBook_unk* p = begin();
        while (last > first) {
            --p;
            --last;
            new (p) LibraryBook_unk(*last);
            mStart--;
            mSize++;
        }
    }
    void PushFront_unk(LibraryBook_unk* first, LibraryBook_unk* last) { PushFrontOne_unk(first, last); }
    LibraryBook_unk* mData;
    unsigned int mSize;
    unsigned int mCap;
    void* mAlloc;
    unsigned int mStart;
};

typedef std::vector<LibraryBook_unk> LibraryBooks_unk;

static inline void AllocBooks_unk(LibraryBooks_unk& v, LibraryBookBuf_unk& buf, unsigned int n) {
    unsigned int cap = v.__grow_cap_unk(v.mSize + n - v.mCap);
    buf.mData = LibraryBooks_unk::__allocate(cap);
    buf.mCap = cap;
    buf.mStart = v.mSize;
}

static inline void SwapBooks_unk(LibraryBooks_unk& v, LibraryBookBuf_unk& buf) {
    buf.PushFront_unk(v.mData, v.mData + v.mSize);
    v.mSize = 0;
    std::__vec_swap_unk(v.mCap, buf.mCap);
    std::__vec_swap_unk(v.mData, buf.mData);
    v.mSize = buf.mSize;
    buf.mSize = 0;
}

// inferred: same as the generic member, but the buffer is freed through a pointer to it instead of by its
// destructor: the original keeps its address in r19 (addi r19, r1, 0x14; cmpwi r19, 0 before the
// free), behind the new storage (mr r20, r3); the `this` of the destructor goes in front of it
template <>
inline void std::vector<LibraryBook_unk>::__insert_realloc_unk(size_type n, const LibraryBook_unk& x) {
    LibraryBookBuf_unk buf(&this->mCap);
    AllocBooks_unk(*this, buf, n);
    buf.Append_unk(n, x);
    SwapBooks_unk(*this, buf);
    LibraryBookBuf_unk* p = &buf;
    if (p != 0 && p->mData != 0) {
        p->mSize = 0;
        ::operator delete(p->mData);
    }
}

void LibraryTask::fn_80469D60(const void* data, unsigned int size, int unlock) {
    mBooks.__shrink_unk(0);
    atn::CsvU csv((const wchar_t*)data, size / 2);
    do {
        const wchar_t* field = csv.fn_8005B9CC();
        if (*field == L';' || *field == L'#') {
            continue;
        }
        LibraryBook_unk book;
        book.mId = fn_800DC1DC(field);
        if (book.mId != 0 && lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(book.mId) == 0) {
            if (unlock == 0) {
                continue;
            }
            lbl_8087F430->fn_80370320(book.mId, 1, 0);
        }
        atn::Font_unk* font = lbl_8087EEC8;
        font->fn_8006F420(book.mName, csv.fn_8005B9CC(), 0x10);
        wcscpy(book.mTitle, csv.fn_8005B9CC());
        mBooks.push_back(book);
    } while (csv.fn_8005BBF8());
}

void LibraryTask::fn_8046A20C() {
    m54->mFlags &= ~4;
    atn::D2A_DrawRect pos;
    int isNew;
    for (int i = 0; i < 10; i++) {
        char name[0x40];
        sprintf(name, "list_point%d", i + 1);
        pos = GetPanePos_unk(m54, name);
        m58[i]->SetValues1_unk("basePos", *(atn::D2A_DrawRect*)&pos);
        int index = i + mTop;
        if (index < (int)mBooks.size()) {
            LibraryBook_unk* book = &mBooks[index];
            isNew = book->mId > 0 && lbl_8087F430->fn_80370174(book->mId) == 1;
            m58[i]->SetText_unk("bookName", book->mTitle);
            m58[i]->SetValue0_unk("newIcon", isNew ? 1.0f : 0.0f);
            m58[i]->mFlags &= ~4;
        }
    }
}

static const char* const sBookD2A[] = {"library_book_list2.d2a", "library_book_list.d2a", "library_book_pic.d2a"};

BookTask::BookTask(atn::Task* parent, const char* name, const wchar_t* title)
    : atn::Task(parent), mPrevState(0), mState(0), mLoad(0), mFade(0.0f), mTextFade(0.0f), mFlashL(0), mFlashR(0),
      mPage(0) {
    m50 = fn_801F3FF8(this, "/data/d2anime/library_book_base.d2a", 0);
    m50->fn_800D246C(1);
    for (int i = 0; i < 3; i++) {
        m54[i] = fn_801F3FF8(this, sBookD2A[i], 0);
        m54[i]->fn_800D246C(1);
        m60[i] = fn_801F3FF8(this, sBookD2A[i], 0);
        m60[i]->fn_800D246C(1);
    }
    mTitle = title;
    char path[0x100];
    sprintf(path, "database/library/%s_xx.u16", name);
    mFile.vf0C(path);
}

LibraryPage_unk::~LibraryPage_unk() {}

BookTask::~BookTask() {
    mPages.Free_unk();
}

int BookTask::vf0C() {
    if (mLoad == 0) {
        if (mFile.fn_80473F50()) {
            return 0;
        }
        if (!fn_800D3FA4()) {
            return 0;
        }
        fn_8046B798(mFile.fn_80470580(), mFile.fn_8047059C());
        fn_804A39EC(m50, 1, 0, 0.0f, 1.0f);
        SetLayoutValue_unk(&m50->mData.m10, "fade", 0.0f);
        m50->mFlags |= 4;
        for (int i = 0; i < 3; i++) {
            fn_804A39EC(m54[i], 1, 0, 0.0f, 1.0f);
            m54[i]->mFlags |= 4;
            fn_804A39EC(m60[i], 1, 0, 0.0f, 1.0f);
            m60[i]->mFlags |= 4;
        }
        mLoad = 1;
    } else if (mLoad == 1) {
        for (unsigned int i = 0; i < mPages.mSize; i++) {
            if (mPages.mData[i].mPicture.fn_800D59B8()) {
                return 0;
            }
        }
        LibraryPage_unk* page = &mPages[0];
        if (page->mLeft == 2) {
            m54[2]->fn_801F4E30("picture", ((atn::LoadHandle*)(&page->mPicture.m20))->fn_80473F18());
        }
        if (page->mRight == 2) {
            m60[2]->fn_801F4E30("picture", ((atn::LoadHandle*)(&page->mPicture.m20))->fn_80473F18());
        }
        mLoad = 2;
        return 1;
    }
    return 0;
}

void BookTask::vf10() {
    int l = mFlashL - 1;
    mFlashL = l < 0 ? 0 : l;
    int r = mFlashR - 1;
    mFlashR = r < 0 ? 0 : r;
    if (mState == 1) {
        fn_8046ACDC();
    }
    fn_8046A9D0();
}

void BookTask::vf14() {
    m50->mFlags |= 4;
    for (int i = 0; i < 3; i++) {
        m54[i]->mFlags |= 4;
        m60[i]->mFlags |= 4;
    }
    fn_8046AE7C();
}

void BookTask::vf1C(int state) {
    mPrevState = mState;
    mState = state;
    switch (state) {
    case 3:
        mFlashR = 10;
        m50->mFrame = 0.0f;
        break;
    case 4:
        mFlashL = 10;
        m50->mFrame = m50->mData.mEndFrame;
        break;
    }
}

inline float LibMin_unk(float a, float b) {
    return (b < a) ? b : a;
}
inline float LibMax_unk(float a, float b) {
    return (b > a) ? b : a;
}

void BookTask::fn_8046A9D0() {
    switch (mState) {
    case 0:
        m50->mFrame = m50->mData.mEndFrame;
        m50->mSpeed = 0.0f;
        mFade = LibMin_unk(mFade + 0.1f, 1.0f);
        if (mFade >= 1.0f) {
            vf1C(1);
        }
        break;
    case 2:
        m50->mFrame = m50->mData.mEndFrame;
        m50->mSpeed = 0.0f;
        mFade = LibMax_unk(mFade - 0.1f, 0.0f);
        if (mFade <= 0.0f) {
            vf1C(5);
        }
        break;
    case 1:
        m50->mFrame = m50->mData.mEndFrame;
        m50->mSpeed = 0.0f;
        mFade = 1.0f;
        break;
    case 3:
        m50->mSpeed = 2.0f;
        if (IsEnd_unk(m50)) {
            vf1C(1);
        }
        break;
    case 4:
        m50->mSpeed = -2.0f;
        if (m50->mFrame <= 0.0f) {
            vf1C(1);
        }
        break;
    }
    int state = mState;
    switch (mState) {
    case 0:
    case 1:
    case 2:
        mTextFade = mFade;
        break;
    case 3:
    case 4: {
        float frame = m50->mFrame;
        if (frame < 6.0f) {
            mTextFade = 1.0f - frame / 6.0f;
        } else if ((float)__fabs(frame - 16.0f) < 1.1920929e-07f) {
            mTextFade = 0.0f;
            if (state == 3) {
                mPage++;
            } else if (state == 4) {
                mPage--;
            }
            LibraryPage_unk* page = &mPages[mPage];
            if (page->mLeft == 2) {
                m54[2]->fn_801F4E30("picture", ((atn::LoadHandle*)(&page->mPicture.m20))->fn_80473F18());
            }
            if (page->mRight == 2) {
                m60[2]->fn_801F4E30("picture", ((atn::LoadHandle*)(&page->mPicture.m20))->fn_80473F18());
            }
        } else if (frame > m50->mData.mEndFrame - 6.0f) {
            mTextFade = 1.0f - (m50->mData.mEndFrame - frame) / 6.0f;
        } else {
            mTextFade = 0.0f;
        }
        break;
    }
    }
}

void BookTask::fn_8046ACDC() {
    void* pad = lbl_8087EF70;
    if (fn_800A555C(pad, 0, 5)) {
        fn_800C31F4(sSeTable[1], 0, -1, 1.0f);
        vf1C(2);
    } else if (fn_800A555C(pad, 0, 0x18) || fn_800A555C(pad, 0, 3)) {
        if (mPage + 1 < mPages.mSize) {
            fn_800C31F4(sSeTable[2], 0, -1, 1.0f);
            vf1C(3);
        }
    } else if (fn_800A555C(pad, 0, 0x17) || fn_800A555C(pad, 0, 2)) {
        if (mPage - 1 >= 0) {
            fn_800C31F4(sSeTable[2], 0, -1, 1.0f);
            vf1C(4);
        }
    }
}

// inferred: line of text of one page; name invented
static inline std::basic_string<wchar_t>& Line_unk(std::basic_string<wchar_t>* lines, int side) {
    return lines[side];
}
void BookTask::fn_8046AE7C() {
    m50->mFlags &= ~4;
    float width = fn_8006EF48(lbl_8087EEC8, 20.0f, mTitle.c_str(), 1, 1, 0.0f);
    SetLayoutValue_unk(LayoutOf_unk(m50), "strLength", width);
    SetLayoutValue_unk(LayoutOf_unk(m50), "fade", mFade);
    SetLayoutText_unk(LayoutOf_unk(m50), "bookName", mTitle.c_str());
    m50->SetNumber_unk("page", mPage + 1, 0);
    m50->SetNumber_unk("pageSdw", mPage + 1, 0);
    m50->SetNumber_unk("pageMax", mPages.mSize, 0);
    m50->SetNumber_unk("pageMaxSdw", mPages.mSize, 0);
    atn::D2A_DrawRect left;
    atn::D2A_DrawRect right;
    left = GetPanePos_unk(m50, "page_l");
    right = GetPanePos_unk(m50, "page_r");
    for (int i = 0; i < 3; i++) {
        SetLayoutValue_unk(LayoutOf_unk(m54[i]), "fade", mTextFade);
        (m54[i])->fn_801F4728("basePos", &left);
        SetLayoutValue_unk(LayoutOf_unk(m60[i]), "fade", mTextFade);
        (m60[i])->fn_801F4728("basePos", &right);
    }
    LibraryPage_unk* page = &mPages[mPage];
    m54[page->mLeft]->mFlags &= ~4;
    m60[page->mRight]->mFlags &= ~4;
    std::basic_string<wchar_t> text =
        fn_800DFB40(page->mText.c_str(), lbl_8087E038, lbl_8087E030, 0.0f, 1, 1, 0, 1);
    std::basic_string<wchar_t> lines[3];
    int count = 0;
    int side = 0;
    unsigned int pos = 0;
    while (side < 2) {
        unsigned int end = text.find(L'\n', pos);
        if (end != std::basic_string<wchar_t>::npos) {
            Line_unk(lines, side) += text.substr(pos, end + 1 - pos);
            pos = end + 1;
            if (++count >= lbl_8087E03C) {
                count = 0;
                side++;
            }
        } else {
            Line_unk(lines, side) += text.substr(pos);
            break;
        }
    }
    if (page->mLeft != 2) {
        SetLayoutText_unk(LayoutOf_unk(m54[0]), "text", lines[0].c_str());
        SetLayoutText_unk(LayoutOf_unk(m54[1]), "text", lines[0].c_str());
        SetLayoutText_unk(LayoutOf_unk(m60[0]), "text", lines[1].c_str());
        SetLayoutText_unk(LayoutOf_unk(m60[1]), "text", lines[1].c_str());
    } else {
        SetLayoutText_unk(LayoutOf_unk(m54[0]), "text", lines[0].c_str());
        SetLayoutText_unk(LayoutOf_unk(m54[1]), "text", lines[0].c_str());
        SetLayoutText_unk(LayoutOf_unk(m60[0]), "text", lines[0].c_str());
        SetLayoutText_unk(LayoutOf_unk(m60[1]), "text", lines[0].c_str());
    }
    SetLayoutValueAt_unk(&m54[0]->mData.m10, "textPos", 2, lbl_8087E030);
    SetLayoutValueAt_unk(&m54[0]->mData.m10, "textPos", 3, lbl_8087E034);
    SetLayoutValueAt_unk(&m54[1]->mData.m10, "textPos", 2, lbl_8087E030);
    SetLayoutValueAt_unk(&m54[1]->mData.m10, "textPos", 3, lbl_8087E034);
    SetLayoutValueAt_unk(&m60[0]->mData.m10, "textPos", 2, lbl_8087E030);
    SetLayoutValueAt_unk(&m60[0]->mData.m10, "textPos", 3, lbl_8087E034);
    SetLayoutValueAt_unk(&m60[1]->mData.m10, "textPos", 2, lbl_8087E030);
    SetLayoutValueAt_unk(&m60[1]->mData.m10, "textPos", 3, lbl_8087E034);
    m54[0]->fn_801F4DDC("textObj", lbl_8087E040);
    m54[1]->fn_801F4DDC("textObj", lbl_8087E040);
    m60[0]->fn_801F4DDC("textObj", lbl_8087E040);
    m60[1]->fn_801F4DDC("textObj", lbl_8087E040);
}

// inferred: instantiated right after its first use, as in atn/FileUtil_unk: its "basic_string:
// out_of_range" follows the strings of fn_8046AE7C in the pool (the linker drops the copy)
template std::basic_string<wchar_t> std::basic_string<wchar_t>::substr(std::basic_string<wchar_t>::size_type pos,
    std::basic_string<wchar_t>::size_type n) const;

// inferred: the text of a font field converted to a path; the arguments are evaluated from the last (inline with
// the font at the end, as the callrev form of cierres-20261201b; regperm, mixto4-20261213)
static inline int FontText_unk(int size, const wchar_t* text, char* out, atn::Font_unk* font) {
    return font->fn_8006F420(out, text, size);
}

// inferred: the CsvU address in a saved register as in the original (empty ~CsvBase())
void BookTask::fn_8046B798(const void* data, unsigned int size) {
    mPages.Free_unk();
    atn::CsvU csv((const wchar_t*)data, size / 2);
    int count = 0;
    do {
        const wchar_t* field = csv.fn_8005B9CC();
        if (*field != L'#') {
            if (*field != L';') {
                count++;
            }
        }
    } while (csv.fn_8005BBF8());
    mPages.Resize_unk(count, 0);
    csv.atn::CsvU::SetData((const wchar_t*)data, size / 2);
    unsigned int i = 0;
    do {
        const wchar_t* field = csv.fn_8005B9CC();
        if (*field == L'#' || *field == L';') {
            continue;
        }
        LibraryPage_unk* page = &mPages[i];
        page->m00 = fn_800DC1DC(field);
        page->mLeft = fn_800DC1DC(csv.fn_8005B9CC());
        page->mRight = fn_800DC1DC(csv.fn_8005B9CC());
        char path[0x100];
        memset(path, 0, sizeof(path));
        FontText_unk(0x100, csv.fn_8005B9CC(), path, lbl_8087EEC8);
        if (path[0] != 0) {
            strcat(path, ".texture");
            page->mPicture.fn_800D5908(path);
        }
        page->m3C = csv.fn_8005B9CC();
        std::basic_string<wchar_t> text(csv.fn_8005B9CC());
        page->mText = text;
        i++;
    } while (csv.fn_8005BBF8());
}

LibraryPage_unk::LibraryPage_unk() {}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<wchar_t>::reserve(std::basic_string<wchar_t>::size_type);
