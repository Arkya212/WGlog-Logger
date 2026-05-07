# istream Buffer

## 🧩 Key Concepts in `istream` Buffers

<https://www.cs.helsinki.fi/group/boi2016/doc/cppreference/reference/en.cppreference.com/w/cpp/io/basic_streambuf.html>

- goal is to absorb as much of input str as possible in the buffer
- **setg**: Initializes the get area pointers (`eback`, `gptr`, `egptr`).  
  - `eback`: start of buffer  
  - `gptr`: current read position  
  - `egptr`: one past the last valid character  

- **showmanyc**: Reports how many characters are *available to read without blocking*.  
  - Returns `-1` if unknown or no characters are available.  
  - If >0, that’s the number of chars ready to be read immediately.  

- **in_avail**: Returns how many characters can be read from the buffer without triggering an `underflow`.  
  - Computed as `egptr() - gptr()`.  
  - If buffer empty, it may call `showmanyc()` to check availability.  

- **underflow**: Called when the buffer is empty (`gptr >= egptr`).  
  - Ensures at least one character is available.  
  - Returns that character (converted to `int_type`) or `traits_type::eof()` if none.  
  - Typically refills the buffer and resets pointers via `setg`.  

- **uflow**: Like `underflow`, but also advances the `gptr` (consumes the character).  

- **xsgetn**: Reads multiple characters into a user-provided buffer.  
  - Returns the number of successfully read characters.  

- **gbump**: Advances `gptr` by a given count (skips characters).  

---

## 🔄 Workflow Visualization

1. **Initial state**: Buffer empty, `gptr == egptr`.  
2. **Read request**:  
   - `in_avail()` checks if anything is buffered.  
   - If not, `underflow()` is triggered.  
3. **Underflow refill**:  
   - Calls external source (file, string, etc.) to fetch data.  
   - Uses `setg()` to reset pointers.  
   - Returns first character.  
4. **Subsequent reads**:  
   - As long as `gptr < egptr`, characters are read directly.  
   - `gbump()` moves the pointer forward.  
5. **Buffer exhaustion**:  
   - When `gptr == egptr`, cycle repeats with another `underflow()`.  

---

## ✅ Corrections to Your Notes

- `showmanyc()` does **not** “absorb” characters — it only reports availability. Actual absorption happens in `underflow()` or `uflow()`.  
- `in_avail()` is strictly `egptr - gptr`. It doesn’t itself copy data; it just reports.  
- If `buffsize > input chars`, `underflow()` still gets called once to load what’s available. After that, reads proceed until exhausted.  
- `underflow()` doesn’t guarantee “one char” — it tries to make at least one available, but may return `eof` if none exist.  

---

Think of it like this:  

- `in_avail()` is the **peek counter**.  
- `showmanyc()` is the **oracle** (how many might be available).  
- `underflow()` is the **refiller**.  
- `uflow()` is the **refiller + consumer**.  
- `xsgetn()` is the **bulk reader**.  
- `gbump()` is the **pointer mover**.

---

## 🧩 Key Concepts in `ostream` Buffers

- **setp**: Initializes the put area pointers (`pbase`, `pptr`, `epptr`).  
  - `pbase`: start of buffer  
  - `pptr`: current write position  
  - `epptr`: one past the end of buffer  

- **xsputn**: Writes multiple characters into the buffer.  
  - Equivalent to repeated calls to `sputc()`.  
  - If buffer fills (`pptr == epptr`), may trigger `overflow()`.  

- **overflow**: Called when the buffer is full.  
  - Ensures space for at least one more character.  
  - Writes pending data out (to file, socket, etc.) or expands buffer.  
  - Returns the written character (converted to `int_type`) or `traits_type::eof()` if failure.  
  - Must follow req: <https://en.cppreference.com/cpp/io/basic_streambuf/overflow#Implementation_requirements>

- **pbump**: Advances `pptr` by a given count (like `gbump` for get area).  

- **Pending data**: Any characters in the buffer not yet flushed to the external sink.  

---

### 🔄 Workflow Visualization

1. **Initial state**: Buffer empty, `pptr == pbase`.  
2. **Write request**:  
   - `xsputn()` or `sputc()` writes characters into buffer.  
   - `pptr` advances with each write.  
3. **Buffer fills**:  
   - When `pptr == epptr`, buffer is full.  
   - `overflow()` is triggered.  
4. **Overflow handling**:  
   - Flushes buffer contents to external sink (file, device, etc.).  
   - Resets `pptr` to `pbase`.  
   - Inserts the new character.  
5. **Subsequent writes**:  
   - Continue until buffer fills again.  
   - Cycle repeats with `overflow()`.  

---

## ✅ Corrections & Clarifications

- `std::streambuf` indeed provides **no default buffer** — you must supply memory via `setp()` or override `overflow()`.  
- `overflow()` must guarantee space for **at least one character** (per standard requirements).  
- `pbump()` only moves the pointer; it doesn’t flush or write. You must ensure it doesn’t move past `epptr`.  
- `xsputn()` is bulk write, but internally it may repeatedly call `overflow()` if the buffer fills.  

---

## 🧭 Symmetry Between Get and Put Areas

| **Get Area (istream)** | **Put Area (ostream)** |
|-------------------------|-------------------------|
| **setg** sets `eback`, `gptr`, `egptr` | **setp** sets `pbase`, `pptr`, `epptr` |
| **underflow** refills buffer | **overflow** flushes buffer |
| **uflow** consumes one char | **sputc** writes one char |
| **xsgetn** bulk read | **xsputn** bulk write |
| **gbump** advances read pointer | **pbump** advances write pointer |

---

Think of it this way:  

- **Get area** is about *consuming* data safely.  
- **Put area** is about *producing* data safely.  
Both rely on `underflow()` and `overflow()` as the “emergency handlers” when the buffer runs dry or fills up.
