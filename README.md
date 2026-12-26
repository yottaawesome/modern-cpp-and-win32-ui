# Modern C++ and Win32 UI

## Introduction

A sample intended to demonstrate working with various native Win32 GUI windows, controls and layouts with modern C++. Originally spun off from my `win32-experiments` repo after I found the techniques developed there to be useful for serious desktop app development. One partially-complete sample is currently added, but more development will be done over time, alongside better documentation of the techniques applied.

![Demo](img/screenshot.png)

## Rationale

I was motivated to write this sample due to the distinct lack of resources online that demonstrate applying modern C++ to Win32 UIs. The available resources are often stuck in decades old C code, written by people with a Neanderthal-level grasp of C++ stuck in the 90s, or promote rubbish practises like using "C-like C++". Win32 UIs do not have to be a hellscape of dated C codeslop and all the baggage that comes with it -- it's possible to make safe, functional and performant UIs in modern idiomatic C++.

## Building

Visual Studio 2026 with the `Desktop development with C++` workload is required. Make sure `MSVC AddressSanitizer` is enabled in Visual Studio's individual components, as the debug builds are instrumented for memory safety. I use the preview MSVC build tools (installed via the `MSVC Build Tools for x64/x86 (Preview)` Visual Studio component), but this is just a personal preference of mine that isn't strictly necessary and can be disabled in the project settings if you wish to use the current mainline MSVC build tools.

The solution contains the `ModernWin32` static library, the `MultiControlSamples` executable, and a native C++ unit test project. Layout tests can be run through Visual Studio's Test Explorer.

## Using

Open the MultiControlSamples solution, build the solution and, then run the MultiControSamples project. It should initially display an intro panel where you can click a button to launch a sample you wish to view. Currently, only one sample is available -- Progress Bars -- but more will be added. To exit, simply close the window or select `File > Exit`. I strongly recommend using the Show All Files option in Solution Explorer when exploring the project with Visual Studio so you can see the actual layout of the source files on disk.

## Current samples

* **MultiControlSamples:** show a variety of different Win32 controls, including buttons, progress bars, group boxes, along with menus.

## UI elements that will be covered

* Top-level windows;
* Custom child windows;
* Buttons;
* Group boxes;
* Links;
* Rich text edit;
* Progress bars;
* Track bars;
* List views;
* Tree list view;
* Labels/text windows;
* Potentially others.

## Concepts that will be covered

* Using various native Win32 controls;
* Top-level and child windows;
* Control subclassing;
* Custom window classes and windows;
* Strongly-typed message handling;
* Message reflection;
* Callbacks for UI interaction;
* Accounting for, and handling, DPI changes across different monitors;
* Error handling;
* Top-level menus and context menus.

## AI usage statement

The code (alongside other elements like this README) in this repo has largely been developed through tedious manual iteration and experimentation with pushing new C++ features beyond their limits. However, AI was used for developing the layout components (`BasicLayout`, `GridLayout`, etc), because I really couldn't be arsed with manually developing a layout engine that was responsive to resizing, maximisation, etc, as that was tangential to what I wanted to work on in this repo. Beyond that, AI was also used for code review, research, and some general humdrum tasks like unit tests and renaming namespaces across the codebase.
