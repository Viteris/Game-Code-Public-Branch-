cmake_minimum_required(VERSION 4.1)
project(Jivel)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Jivel
        Program/Board/code/Board.cpp
        Program/Board/Board.h
        BoardGenerator.cpp
        BoardGenerator.h
        LinkBoard.cpp
        LinkBoard.h
        MainMechanics.cpp
        Program/Board/code/rng.cpp
        Program/Board/rng.h
        temp.h
        Program/Board/code/Tile.cpp
        Program/Board/Tile.h
        Program/Board/code/Board.cpp
        Program/Board/Board.h
        Program/Board/Tile.h
        Program/Board/code/Tile.cpp
        Program/Board/code/Tile.cpp
        Program/Board/Tile.h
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
        "Program/Board/code/Board - Link.cpp"
        "Program/Board/code/Board - Path.cpp"
        "Program/Board/code/Board - Items.cpp"
        "Program/Board/code/Tile - Link.cpp"
        "Mechanics - Level.cpp"
        "Mechanics - Tool.cpp"
        EventHandler.cpp
        EventHandler.h
        "Mechanics - Tool.cpp"
        SceneHandler.cpp
        SceneHandler.h
        Program/Events/modFunctions.h
        Program/Dialogue/code/Base.cpp
        Program/Dialogue/Base.h
        Program/Board/code/Level.cpp
        Program/Board/Level.h
        Program/Events/code/SaveData.cpp
        Program/Events/SaveData.h
        "Program/Dialogue/code/Base Dialogue.cpp"
        Program/Events/code/ErrorHandler.cpp
        Program/Events/ErrorHandler.h
        "Program/Dialogue/code/Base - Scenes.cpp"
        Program/Board/code/LevelHandler.cpp
        Program/Board/LevelHandler.h)
