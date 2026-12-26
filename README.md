_This project has been created as part of the 42 curriculum by **alaparic**_

# scop

## Description

Computer graphics project that loads and renders a 3D _.obj_ model in an OpenGL window.

<img width="1920" height="1080" alt="42spin" src="https://github.com/user-attachments/assets/a20718ac-420b-4e4a-82cd-a578c1b4510e" />

## Dependencies used

- GLFW 3 — window and input
- GLAD — OpenGL function loader (`src/glad.c` & `include/glad/glad.h`)
- KHR platform header (`include/KHR/khrplatform.h`)
- OpenGL 3.3 core profile driver

## Instructions

If GLFW is not already installed on your system follow these steps:

### Linux

```bash
python3 -m pip install --user glad
python3 -m glad --generator=c --spec=gl --profile=core --api="gl=3.3" --extensions="" --out-path=/tmp/glad_out
cp /tmp/glad_out/include/glad/glad.h include/glad/glad.h
cp /tmp/glad_out/include/KHR/khrplatform.h include/KHR/khrplatform.h
cp /tmp/glad_out/src/glad.c src/glad.c
```

### MacOS

```bash
brew install glfw
```

---

Compile the project:

```bash
make
```

Run the program.

It takes the path to the _.obj_ file as first argument and optionally the texture file path as second argument.

```bash
./scop models/42.obj
./scop models/gnome.obj textures/gnome.bmp
```

## Resources

The main resource followed for this project is the wonderful tutorial and explanation in [learnopengl.com](https://learnopengl.com/).

- [learnopengl.com](https://learnopengl.com/) (article/tutorial)
- [How does OpenGL Work?](https://www.youtube.com/watch?v=Ffi-eKJWwuE&t=438s) (video)
- [Introduction to shaders: Learn the basics!](https://youtu.be/3mfvZ-mdtZQ?si=kIhIe_5zB72jW1Px) (video)
- [Learn OpenGL tutorial series](https://youtube.com/playlist?list=PLPaoO-vpZnumdcb4tZc4x5Q-v7CkrQ6M-&si=AvHLDZzSFY0PPfgp) (video)

### AI use

AI was used to develop some aspects of the project:

- Understanding and explanations of specific concepts: shaders & graphics pipeline
- Overview and remaining missing implementation aspects, kept track of what was missing and helped decide what needed to be developed first in order to speed up development
- Bug fixes and code quality suggestions
- Creating the _magnitopic\*.obj_ models

## Gallery

<img width="912" height="744" alt="gnome" src="https://github.com/user-attachments/assets/c674a899-8040-4226-98b8-5008b1bcd041" />

_gnome.obj_

<img width="912" height="744" alt="cat" src="https://github.com/user-attachments/assets/2dafb1c2-c644-4c4a-818a-fcc161bcb1bb" />

_cat.obj_

<img width="1280" height="720" alt="skull_spin" src="https://github.com/user-attachments/assets/42498c9c-4a14-42c6-bcb1-0b1e1e47eb6f" />

_skull.obj_
