*This project has been created as part of the 42 curriculum by danfern3.*

# miniRT

## Description

miniRT is a small ray tracer written in C. It reads a `.rt` scene description and renders the scene in a MiniLibX window using ray-object intersections, ambient lighting, diffuse lighting, and hard shadows.

The mandatory program supports planes, spheres, and closed cylinders, including hits on the inside of objects. The bonus build adds Phong specular highlights, checkerboard patterns, colored multi-spot lights, cones, and bump mapping.

## Instructions

Dependencies: `cc`, `make`, `cmake`, GLFW, and the math library.

```bash
git submodule update --init --recursive
make
./miniRT scenes/sphere.rt
```

Bonus build:

```bash
make bonus
./miniRT scenes/bonus/specular.rt
```

Useful scenes:

- `scenes/sphere.rt`, `scenes/plane.rt`, `scenes/cylinder.rt`
- `scenes/shadow.rt`, `scenes/inside_sphere.rt`, `scenes/inside_cylinder.rt`
- `scenes/subject_example.rt` (subject sample) and `scenes/mandatory_view.rt`
- `scenes/invalid/` for parse-error checks
- `scenes/bonus/` for bonus features

Controls: `ESC` or the window close button quit the program.

Parse errors print `Error` followed by an explicit message.

Development flags:

```bash
make SANITIZE=1
make re
make fclean
```

## Resources

- 42 miniRT subject
- Scratchapixel, *Ray Tracing: Rendering a Sphere*
- Scratchapixel, *Minimal Ray Tracer: Rendering Simple Shapes*
- MLX42 documentation
- `man 3 math`

### AI usage

AI was used to help plan the project structure, recall ray-tracing formulas, and draft the first implementation of the parser, intersections, lighting, and bonus features. The generated code was compiled, rendered, and corrected against the subject, including Norm constraints, error handling, and visual checks of the mandatory and bonus scenes.
