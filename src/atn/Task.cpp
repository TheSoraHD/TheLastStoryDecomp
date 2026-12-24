#include "atn/Task.h"

// Task tree of the engine: every task is linked to its parent (first child at 0x18, next sibling at
// 0x1C). The root is updated with fn_800D2494, drawn with fn_800D2AD8 and killed tasks are deleted with
// fn_800D2D7C (game/main). Function names are not known; the recursive helpers are static.

namespace atn {

} // namespace atn

// inferred: counters of the task system, defined in atn/TaskBase.cpp
extern "C" atn::TaskStats_unk lbl_807C75D8;

// inferred: set when a task is killed; fn_800D2D7C only walks the tree when it is set
static int lbl_8087EFF0;

// inferred: release assert of the original (the expression is evaluated, the result is ignored). As a
// statement (`if`) and not as an `&&` expression: the expression form is bigger for the inliner and the
// recursive helpers (fn_800D498C, fn_800D51EC) get one level of inlining less than in the original.
#define TASK_ASSERT_VALID(t) do { if (t) (t)->IsValid(); } while (0)

// inferred: mapping tables used by the material and shader code (atn/MaterialParser_unk,
// atn/Shader_unk). They are at the start of the split; they may belong to another file.
extern "C" int fn_800D1C60(int mode) {
    if (mode == 0) {
        return 0;
    }
    if (mode == 1) {
        return 1;
    }
    if (mode == 2) {
        return 3;
    }
    if (mode == 3) {
        return 2;
    }
    if (mode == 6) {
        return 5;
    }
    if (mode == 5) {
        return 6;
    }
    if (mode == 4) {
        return 4;
    }
    return 7;
}

extern "C" int fn_800D1CD4(unsigned int mode) {
    switch (mode) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    }
    return 0;
}

namespace atn {

static void fn_800D2398(Task* task);
static void fn_800D26A4(Task* task);
static void fn_800D2868(Task* task);
static void fn_800D2C50(Task* task);
static void fn_800D32B8(Task* task);
void fn_800D37B8(Task* task);
static void fn_800D3B74(Task* task);
static int fn_800D4280(Task* task);
static void fn_800D498C(Task* task);
static void fn_800D51EC(Task* task);

// inferred: killed by fn_800D2338
static inline bool IsKilled_unk(const Task* task) {
    return (task->mFlags & 0xDEAD0000) == 0xDEAD0000;
}

Task::Task(Task* parent) : TaskBase(0) {
    fn_800D1D94(parent);
}

void Task::fn_800D1D94(Task* parent) {
    m18 = 0;
    m1C = 0;
    mFlags = 0;
    if (parent != 0) {
        TASK_ASSERT_VALID(parent);
        // inferred: AddChild_unk with the first child tested before the loop (lwz of m18, then
        // lwz/lwzu per link)
        if (this != 0) {
            m20 = parent;
            Task** link = &parent->m18;
            if (*link != 0) {
                do {
                    link = (*link)->GetNextLink_unk();
                } while (*link != 0);
            }
            *link = this;
        }
        Task* root = parent->m24;
        m24 = root;
        if (root != parent) {
            parent->m3C++;
        }
    } else {
        m24 = this;
        m20 = 0;
        mFlags |= 0x52;
    }
    m3C = 0;
    m28 = 0;
    TASK_U64(m30) = 0;
    m40 = 0;
    m24->m3C++;
    lbl_807C75D8.mCount++;
    m44 = 0;
}

// inferred: removes `child` from the children of `parent` (first link tested before the loop)
static inline void UnlinkChild_unk(Task* parent, Task* child) {
    Task** link = &parent->m18;
    if (child != 0) {
        Task* t = *link;
        if (t != 0) {
            while (child != t) {
                link = &t->m1C;
                t = *link;
                if (t == 0) {
                    return;
                }
            }
            *link = t->m1C;
            child->m20 = 0;
        }
    } else {
        *link = 0;
    }
}

Task::~Task() {
    Task* child = m18;
    if (child != 0) {
        fn_800D3B74(child);
    }
    if (m20 != 0) {
        UnlinkChild_unk((Task*)m20, this);
    }
    lbl_807C75D8.mCount--;
    m24->m3C--;
    if (m20 != 0 && m24 != m20) {
        m24->m3C--;
    }
    mFlags = 0;
}

// inferred: kills the task; it is deleted later by fn_800D2D7C
extern "C" void fn_800D2338(Task* task) {
    TASK_ASSERT_VALID(task);
    if (!IsKilled_unk(task)) {
        task->m40 = 1;
        lbl_8087EFF0 = 1;
        task->mFlags |= 0xDEAD0000;
    }
}

// inferred: destroys one task (notifies m28, then the deleter or delete)
static void fn_800D2398(Task* task) {
    task->mFlags |= 0x40;
    if (task->m28 != 0 && task->m28->IsValid() && TASK_U64(task->m30) == TASK_U64(task->m28->mId)) {
        task->m28->vf18(task);
        task->m28 = 0;
        TASK_U64(task->m30) = 0;
    }
    if (task->m44 == 0) {
        delete task;
    } else {
        task->m44(task);
    }
}

void Task::fn_800D246C(int arg) {
    if (arg) {
        mFlags |= 1;
    } else {
        mFlags &= ~1;
    }
}

// inferred: fn_800D26A4 through one more inline level (the original inlines it with the registers of one more
// level: task/first child in r31/r30)
static inline void Wrap26A4_unk(Task* t) {
    fn_800D26A4(t);
}
// inferred: update of the whole tree
void Task::fn_800D2494() {
    TASK_ASSERT_VALID(this);
    if (this->m20 == 0 || (this->mFlags & 0x10)) {
        if (!IsKilled_unk(this)) {
            if (!this->IsFlag_unk(1)) {
                fn_800D2868(this);
            } else {
                Wrap26A4_unk(this);
            }
        }
    }
}

// inferred: update of the children that only get vf0C (flag 1 of the parent)
static void fn_800D26A4(Task* task) {
    Task* child = task->m18;
    if (child != 0) {
        do {
            unsigned int flags = child->mFlags;
            if (!((flags & 0xDEAD0000) == 0xDEAD0000) && !(flags & 4)) {
                if (!(flags & 2)) {
                    if (child->vf0C()) {
                        child->mFlags |= 2;
                    }
                    flags = child->mFlags;
                }
                if (!(flags & 0xDEAD0004)) {
                    fn_800D26A4(child);
                }
            }
            if (child != 0) {
                child = child->m1C;
            }
        } while (child != 0);
    }
}

int Task::vf0C() {
    return 1;
}

static void fn_800D2868(Task* task) {
    Task* child = task->m18;
    if (child != 0) {
        do {
            unsigned int flags = child->mFlags;
            if (!((flags & 0xDEAD0000) == 0xDEAD0000) && !(flags & 4)) {
                if (!(flags & 2)) {
                    if (child->vf0C()) {
                        child->mFlags |= 2;
                    }
                    flags = child->mFlags;
                }
                if ((flags & 0xDEAD0007) == 2) {
                    child->vf10();
                    child->mFlags |= 0x20;
                }
                if (!(child->mFlags & 0xDEAD0004)) {
                    if (!child->IsFlag_unk(1)) {
                        fn_800D2868(child);
                    } else {
                        Wrap26A4_unk(child);
                    }
                }
            }
            if (child != 0) {
                child = child->m1C;
            }
        } while (child != 0);
    }
}

// inferred: draw of the whole tree
// inferred: the `bne + b` of the exit is the `||` with return (docs/trucos-mwcc.md)
void Task::fn_800D2AD8() {
    TASK_ASSERT_VALID(this);
    if (this->m20 == 0 || (this->mFlags & 0x10)) {
        if (IsKilled_unk(this) || this->IsFlag_unk(4)) {
            return;
        }
        fn_800D2C50(this);
    }
}

// inferred: next sibling of a task (name invented; read through an inline like the original)
static inline Task* NextOf_unk(const Task* task) {
    return task->m1C;
}

// inferred: first child of a task (name invented)
static inline Task* FirstOf_unk(const Task* task) {
    return task->m18;
}

static void fn_800D2C50(Task* task) {
    Task* child = task->m18;
    if (child != 0) {
        do {
            unsigned int mask = 0xDEAD0004;
            if (!(child->mFlags & mask)) {
                if ((child->mFlags & 0x22) == 0x22) {
                    child->vf14();
                }
                if (!(child->mFlags & mask)) {
                    fn_800D2C50(child);
                }
            }
            child = NextOf_unk(child);
        } while (child != 0);
    }
}

// inferred: fn_800D32B8 through one more inline level, like Wrap26A4_unk (without it the recursion is expanded
// once more than in the original)
static inline void Wrap32B8_unk(Task* task) {
    fn_800D32B8(task);
}

// inferred: deletes the killed tasks of the tree
void Task::fn_800D2D7C() {
    TASK_ASSERT_VALID(this);
    if (this->m20 == 0 || (this->mFlags & 0x10)) {
        if (lbl_8087EFF0 != 0) {
            Wrap32B8_unk(this);
        }
        lbl_8087EFF0 = 0;
    }
}

// inferred: deletes the killed tasks among the descendants of the task
static void fn_800D32B8(Task* task) {
    Task* child = FirstOf_unk(task);
    if (child != 0) {
        do {
            if (IsKilled_unk(child)) {
                if (--child->m40 > 0) {
                    continue;
                }
                fn_800D37B8(child);
                Task* next = NextOf_unk(child);
                fn_800D2398(child);
                child = next;
            } else if (child != 0) {
                Wrap32B8_unk(child);
                child = child->m1C;
            }
        } while (child != 0);
    }
}

// inferred: deletes all the descendants of the task
void fn_800D37B8(Task* task) {
    if (task->m18 != 0) {
        fn_800D3B74(task->m18);
    }
}

static void fn_800D3B74(Task* task) {
    TASK_ASSERT_VALID(task);
    Task* child = NextOf_unk(task);
    if (child != 0) {
        fn_800D3B74(child);
    }
    child = FirstOf_unk(task);
    if (child != 0) {
        fn_800D3B74(child);
    }
    fn_800D2398(task);
}

void Task::fn_800D3F28(Task* child) {
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        child->m28 = this;
        TASK_U64(child->m30) = TASK_U64(mId);
    } else if (m28 != 0) {
        m28 = 0;
        TASK_U64(m30) = 0;
    }
}

// inferred: nonzero when every descendant is ready (flag 2, set once its vf0C returns nonzero)
int Task::fn_800D3FA4() {
    Task* child = m18;
    if (child != 0) {
        return fn_800D4280(child);
    }
    return 1;
}

static int fn_800D4280(Task* task) {
    int ready = 1;
    if (!task->IsFlag_unk(2)) {
        return 0;
    }
    Task* child = FirstOf_unk(task);
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        ready = fn_800D4280(child);
    }
    if (ready) {
        child = NextOf_unk(task);
        if (child != 0) {
            TASK_ASSERT_VALID(child);
            ready = fn_800D4280(child);
        }
    }
    return ready;
}

void Task::fn_800D4558() {
    Task* child = m18;
    if (child != 0) {
        fn_800D498C(child);
    }
}

static void fn_800D498C(Task* task) {
    Task* child = FirstOf_unk(task);
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        fn_800D498C(child);
    }
    child = NextOf_unk(task);
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        fn_800D498C(child);
    }
    task->mFlags |= 4;
}

void Task::fn_800D4DB8() {
    Task* child = m18;
    if (child != 0) {
        fn_800D51EC(child);
    }
}

static void fn_800D51EC(Task* task) {
    Task* child = FirstOf_unk(task);
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        fn_800D51EC(child);
    }
    child = NextOf_unk(task);
    if (child != 0) {
        TASK_ASSERT_VALID(child);
        fn_800D51EC(child);
    }
    task->mFlags &= ~4;
}

} // namespace atn
