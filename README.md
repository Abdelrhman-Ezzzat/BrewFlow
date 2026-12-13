# BrewFlow: Coffee Shop Order System

Course project for Software Design Patterns (SET412).

BrewFlow is a C++17 console application that handles coffee shop orders. It uses five design patterns: Decorator, Factory, Strategy, Observer and Singleton.

## Files
- `brewflow.h`: all pattern classes (header only)
- `brewflow_main.cpp`: demo program
- `tests.cpp`: 19 checks across the five patterns
- `extension_demo.cpp`: adds a discount, an add-on and a notification channel without changing existing classes
- `without_patterns.cpp`: the same behaviour written without patterns, for comparison
- `uml.mmd`, `uml.png`: UML class diagram
- `brewflow.html`: browser version of the app
- `deck/project`: presentation source

## Build and run
    g++ -std=c++17 -Wall -Wextra -pedantic -o brewflow brewflow_main.cpp && ./brewflow
    g++ -std=c++17 -Wall -Wextra -pedantic -o tests tests.cpp && ./tests

Open `brewflow.html` in a browser to use the web version.
