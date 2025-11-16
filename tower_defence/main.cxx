import game;

int main() {
    Game game;

    while (game.running) {
        game.handleEvents();
        game.update();
        game.render();
    }
}

