@echo off
taskkill /F /IM MangaManagerGUI.exe >nul 2>&1
g++ -std=c++17 MangaManagerGUI.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp -lgdiplus -lcomctl32 -mwindows -o MangaManagerGUI.exe && MangaManagerGUI.exe