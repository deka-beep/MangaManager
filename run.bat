
@echo off
taskkill /F /IM programme.exe >nul 2>&1
g++ -std=c++17 main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp AudioService.cpp -o programme && programme.exe