# Voxel Engine

![Screenshot](Screenshot.png)

A simple voxel-based engine developed for educational purposes, exploring the fundamentals of 3D graphics programming, procedural terrain generation, and voxel world rendering.

The project focuses on understanding the core concepts behind voxel engines while keeping the implementation straightforward and beginner-friendly.

## Controls

- **WASD** – Movement
- **Mouse** – Look around
- **F5** – Toggle wireframe mode

## Features

- **Voxel-based world:** Represents the world using a grid of individual voxels.
- **Procedural terrain generation:** Uses FastNoise Lite for noise-based terrain generation.
- **Naive Meshing:** Generates geometry by processing individual voxel faces.
- **Neighbour Face Culling:** Avoids generating faces hidden by neighbouring solid voxels, reducing unnecessary geometry.
- **3D Rendering:** Uses OpenGL for rendering the voxel world.

## Meshing

The engine uses a naive meshing approach with neighbour face culling.

Each voxel is processed individually, and its faces are checked against neighbouring voxels. A face is generated only if the neighbouring voxel is empty or non-existent.

This reduces the number of unnecessary faces rendered while keeping the meshing algorithm simple and easy to understand.

> **Note:** This project does not currently implement advanced meshing techniques such as Greedy Meshing.

## Technologies & Libraries

The project uses the following libraries:

| Library | Purpose |
|---|---|
| [GLFW](https://www.glfw.org/) | Window creation and input handling |
| [GLEW](https://glew.sourceforge.net/) | OpenGL extension loading |
| [FastNoise Lite](https://github.com/Auburn/FastNoiseLite) | Procedural noise generation |
| [GLM](https://github.com/g-truc/glm) | Mathematics library for graphics programming |
| [STB](https://github.com/nothings/stb) | Single-header libraries for image loading and related utilities |

## Platform Support

Currently, the project supports:

- **Windows**

Other operating systems are not supported or tested.

## Building & Running

Clone the repository:

```bash
git clone <repository-url>
```

Follow the project's build instructions to compile and run the engine.

## Project Goals

This project was created primarily for educational purposes, with the goal of exploring the fundamentals of voxel-based rendering, procedural terrain generation, and 3D graphics programming.

## License

This project is licensed under the MIT License.

You are free to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the software, provided that the original copyright and license notice are included.

See the [LICENSE](LICENSE) file for the full license text.

---

