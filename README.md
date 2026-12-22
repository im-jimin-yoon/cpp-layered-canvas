# Layered Canvas in C++

Object-Oriented Programming (CAS1102) · Yonsei University · Fall 2026

This coursework project extends an earlier shape hierarchy with a canvas that groups circles, rectangles, and triangles into named layers. It prints the layer structure and sums the areas of the shapes in each layer. Overlapping areas count more than once.

[설계 과정과 테스트 기록 (한국어)](DESIGN.md) · [Canvas implementation](Canvas.cpp) · [Demo and tests](main.cpp)

## What happens when you copy a canvas?

The part I wanted to check was whether I could delete a layer from the original canvas without affecting its copies. Each layer stores a vector of `Shape*` pointers. Copying the vector alone would leave both canvases pointing to the same shapes.

In [Canvas.cpp](Canvas.cpp), the copy constructor and assignment operator call each shape's virtual `clone()` method. This creates a separate object of the same type in the new canvas.

I added a test with a rectangle of area 20 and a triangle of area 12. Checking that all three canvases had area 32 was only the first step. I then removed the layer from the original.

| Canvas | Before removal | After removal |
| --- | ---: | ---: |
| Original | 32 | 0 |
| Copy constructed | 32 | 32 |
| Assigned over an existing canvas | 32 | 32 |

## Build and run

From the repository root with GCC on Linux:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o canvas
./canvas
```

The program runs the demo and eight assertions, including self-assignment and removal of a missing layer. Leave assertions enabled. Selected output:

```text
UI Layer Area: 43.2743
Garbage Layer Area: 24.5664
Background Layer Area: 50
Total Canvas Area: 117.841
Garbage layer removed: Yes
Garbage Layer Area after removal: 0
Total Canvas Area after Garbage removal: 93.2743
Add tests passed.
```

Layer order may vary because the canvas uses `std::unordered_map`. Destructor messages show when each object is released.

## Ownership

The original exercise uses owning raw pointers. Pass a fresh, non-null heap allocation to `addShapeToLayer` each time. The canvas deletes its shapes when a layer is removed, the canvas is overwritten, or it goes out of scope. A future version could use `std::unique_ptr<Shape>` to make ownership explicit and simplify cleanup if allocation fails during a copy.
