# What's so special about this?

- This is a separate feature, that act as observers for a class during the logging process.
- This library will count the number of instances created and destroyed for a particular class.
- By class, I mean it will be applicable for structs as well.
- This adds overhead during runtime, but logging itself is heavy operation, which I assume it is.
- This technically is NOT logging but a feature provided by Wglog/ to help track object lifetimes.
- All the data about number of copies, moves and ctor/dtor call counts will be provided in separate folder inside Wglog/
