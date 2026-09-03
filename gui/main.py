import pygame
from src.display import display_game
import src.assets as assets
import src.engine_bridge as engine
import src.input as input
import src.board as board
from src.state import UIState

SCREEN_WIDTH  = 800
SCREEN_HEIGHT = 800

pygame.init()

screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))

pygame.display.set_caption("Chess Engine")
pygame.display.set_icon(pygame.image.load(assets.ICON_DIR/"chess_icon.png"))

clock = pygame.time.Clock()

def main():
    running = True

    game_assets = assets.load_assets()
    ui_state = UIState()

    engine.init_engine(16)
    g = engine.create_game()

    engine.new_game(g)
    engine.load_fen(g, "r1b2rk1/pp2pp1p/2np4/8/P3QPqn/N1P2N2/1PB3PP/R1B2RK1 w - - 0 1")

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

            elif event.type == pygame.MOUSEBUTTONDOWN:
                x, y = event.pos
                clicked_sq = input.click_square(x, y)

                move = input.update_ui_state(g, ui_state, clicked_sq)

                if move is not None:
                    engine.make_move(g, move)
                    ui_state.prev_move = move

        # --------------------------------------------------

        screen.fill((30, 30, 30))

        # --------------------------------------------------

        ui_state.check_sq = board.get_check_sq(g)
        display_game(screen, g, ui_state, game_assets)

        # --------------------------------------------------

        pygame.display.flip()
        clock.tick(60)


    engine.destroy_game(g)
    engine.shutdown_engine()

    pygame.quit()


if __name__ == "__main__":
    main()