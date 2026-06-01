# File writer Features

- This feature writes logs greater than 4KB directly into files without them going through buffer path
- We can deduce size of info to be logged at compile time or get it passed by the user
- We can either force the user to put a compile time size, or simply ignore and check at runtime, which
may be cheap bcz info being logged will anyways be in RAM, so we don't need to care about copies
- Another thing is `vector<class>` could increase the size by a lot, so this may cause issues, which
may only be tacked by a runtime thing.
