cmake_minimum_required(VERSION 4.1)
project(Jivel)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Jivel
        Program/Board/Board.h
        Program/Board/code/Board.cpp
        Program/Board/code/Board - Items.cpp
        Program/Board/code/Board - Mechanics.cpp
        Program/Board/code/Board - Path.cpp
        Program/Board/LevelHandler.h
        Program/Board/code/LevelHandler.cpp
        Program/Board/Mechanics.h
        Program/Board/code/Mechanics - Tool.cpp
        Program/Board/code/rng.cpp
        Program/Board/Tile.h
        Program/Board/code/Tile.cpp
        Program/Board/code/Tile - Link.cpp

        Program/Events/ErrorHandler.h
        Program/Events/code/ErrorHandler.cpp
        Program/Events/EventHandler.h
        Program/Events/code/EventHandler.cpp
        Modding/modFunctions.h
        Modding/code/modFunctions.cpp
        Program/Events/SaveData.h
        Program/Events/code/SaveData.cpp
        Program/Events/Sprites.h
        Program/Events/code/Sprites.cpp
        Library/CImag/CImag.h
        Modding/code/physicsLogic.cpp
        Modding/physicsLogic.h
        Modding/code/Player.cpp
        Modding/Player.h

)
