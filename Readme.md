# Pocket Physics

## Description

This is a physics game that teaches you gravity kinda.

## Features

* Drag ability to **place the square anywhere between the whitelines**.
* Ability to **move white lines** by arrow keys.
* Interactive slider to **change gravity**.
* Interactive clock that **shows the time**.
* **secret way** that allows you to input gravity > 20.

### What is the secret way

**Just pass**
```
-nolimit
```

## How to install

* **Download AppImage** from release
```
wget "https://github.com/SREEKEDHARNATH/Pocket-Physics/releases/download/v1.0/Pocket-Physics.AppImage"
```
* **Chmod It**
```
chmod +x Pocket-Physics.AppImage
```
* **Run it**
```
./Pocket-Physics.AppImage
```
* **Clean Up**
```
rm Pocket-Physics.AppImage
```

## Difficulties I Faced

* The **Drag feature** was **moderately tough**.
* **When whiteline moves** if box is outside **it moves it too** this feature **had some issues at first**.


## Tech Stack

* Language:- C++.
* FrameWork:- SDL2.
* Physics Library:- Box2d.
* Assets:- Mine.
* Dependencies:- None except cmake if you are building from source.

## How to compile this from source

Make sure you have **git** and **cmake installed**.
* Clone repo.
```
git clone "https://github.com/SREEKEDHARNATH/Pocket-Physics.git"
```
* Go into it.
```
cd Pocket-Physics
```
* Make the build directory.
```
mkdir build
```
* Init build directory
```
 cmake -B build
```
* Compile
```
cmake --build build
```
* Run it
```
cd build && ./p
```
* Clean Up
```
cd ../.. && rm -rf Pocket-Physics
```


## Credits

To **Newton** and **Einstein** ig as i used their equations on bg.

## Ai Declartion

None

## Assets

All Assets are **Handrawn**.

### How to switch background's

Press 1-5 **not on number pad** and it will switch.


### How to move whiteline's

**Press up** and **down arrow key**.


### How to make the box fall

**Press g** or **go button in bottom right corner**, do note that **Sometimes you have to make it go twice**.

### How to exit

press escape

### How did i reach zero dependencies
Used **Static Libraries** on compiling so it makes it zero dependencies but still you need a **Latest Distro** as glibc cannot be statically liked and if i compile on 2.40 no one can run it on 2.39.