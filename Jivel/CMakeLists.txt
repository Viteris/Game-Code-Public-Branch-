cmake_minimum_required(VERSION 4.1)
project(Jivel)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Jivel
        Board.cpp
        Board.h
        BoardGenerator.cpp
        BoardGenerator.h
        LinkBoard.cpp
        LinkBoard.h
        MainMechanics.cpp
        rng.cpp
        rng.h
        temp.h
        Tile.cpp
        Tile.h
        Board.cpp
        Board.h
        Tile.h
        Tile.cpp
        Tile.cpp
        Tile.h
        generateTreasure.cpp
        generateTreasure.h
        generatePath.cpp
        generatePath.cpp
        generateItems.cpp
        linkTiles.cpp
        modFunctions.cpp
        modFunctions.h
        modFunctions.cpp
        modFunctions.h
        LevelMechanics.cpp
        LevelMechanics.h
        Mechanics.h
        Sprites.cpp
        Sprites.h
        "Board - Link.cpp"
        "Board - Path.cpp"
        "Board - Items.cpp"
        "Tile - Link.cpp"
        "Mechanics - Level.cpp"
        "Mechanics - Tool.cpp")
