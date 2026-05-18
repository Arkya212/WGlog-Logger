#include <iostream>
#include <cstdint>
#include <utility>
#include <string>
#include <vector>
template<typename Derived>
class BaseCrtp
{
  protected:
    struct TrackerToken {};

    // Standard fallback constructors
    BaseCrtp() {}
    ~BaseCrtp() { dtor_cnt++; }
    
    // Notifications for untracked actions
    BaseCrtp(const BaseCrtp&) { std::cout << "   [System] Untracked BaseCrtp Copy Ctor!\n"; }
    BaseCrtp(BaseCrtp&&) noexcept { std::cout << "   [System] Untracked BaseCrtp Move Ctor!\n"; }

    // Explicitly tracked actions routed through macros
    BaseCrtp(TrackerToken) { ctor_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&) { cpy_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&&) noexcept { move_cnt++; total_created_cnt++; }
    
    BaseCrtp& operator=(const BaseCrtp&) { assign_cpy_cnt++; return *this; }
    BaseCrtp& operator=(BaseCrtp&&) noexcept { assign_move_cnt++; return *this; }
    
  public:
    static void printStats(const char* label) {
        std::cout << "\n=== STATS: " << label << " ===\n"
                  << "  Constructors (TRACK_CTOR): " << ctor_cnt << "\n"
                  << "  Copies       (TRACK_COPY): " << cpy_cnt << "\n"
                  << "  Moves        (TRACK_MOVE): " << move_cnt << "\n"
                  << "  Copy Assigns (operator=) : " << assign_cpy_cnt << "\n"
                  << "  Move Assigns (operator=) : " << assign_move_cnt << "\n"
                  << "  Destructors  (~BaseCrtp) : " << dtor_cnt << "\n"
                  << "  Active Tracked Objects   : " << (total_created_cnt - dtor_cnt) << "\n"
                  << "====================================\n";
    }

    static void reset() {
        total_created_cnt = ctor_cnt = dtor_cnt = cpy_cnt = 
        move_cnt = assign_cpy_cnt = assign_move_cnt = 0;
    }
    
  private:
    static inline uint64_t total_created_cnt = 0;
    static inline uint64_t ctor_cnt = 0;
    static inline uint64_t dtor_cnt = 0;
    static inline uint64_t cpy_cnt = 0;
    static inline uint64_t move_cnt = 0;
    static inline uint64_t assign_cpy_cnt = 0;
    static inline uint64_t assign_move_cnt = 0;
};

// CORE FIXED MACROS
#define REGISTER_TRACKING(ClassName) \
    class ClassName : public BaseCrtp<ClassName> { \
    protected: \
        using TrackerBase = BaseCrtp<ClassName>; \
    public:

// Standard Tracked Constructor Definition
#define TRACK_CTOR(ClassName, ...) \
    ClassName(__VA_ARGS__) : TrackerBase(typename TrackerBase::TrackerToken{})
    
// --- Variant A: Custom Implementation (Leaves the method body open for { ... }) ---
#define TRACK_COPY(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy)
    
#define TRACK_MOVE(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other))

#define TRACK_ASSIGN_COPY(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs);

#define TRACK_ASSIGN_MOVE(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs));

// --- Variant B: Tracked Default Implementations (Self-closing blocks for simple member-wise fallback) ---
#define TRACK_COPY_DEFAULT(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy) {}

#define TRACK_MOVE_DEFAULT(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other)) {}

#define TRACK_ASSIGN_COPY_DEFAULT(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs); return *this; }

#define TRACK_ASSIGN_MOVE_DEFAULT(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs)); return *this; }

#define SCOPE_STATS_PRINTER(Label) \
    struct ScopePrinter { \
        const char* lbl; \
        ~ScopePrinter() { BaseCrtp<TrackedItem>::printStats(lbl); } \
    } __printerInstance{Label}