#pragma once

#include <config/ConfigLogger.h>

/*
This formatter, formats the entire Line string.
Control to color the header is with glog, we can't do
much about that in this template
*/

/*
https://wgml.pl/blog/formatting-user-defined-types-fmt
Here, fmt::format() is called on ...Args. It uses ADL
deduction for templates and call fmt::formatter<T>() for every
type T internally, So we don't need any loop for every type.

Just overloading the fmt::formatter<> for specified type will do the job.

https://google.github.io/glog/0.7.1/sinks/#direct-logging

This Custom Sink Callback will change the type: TODO
*/


