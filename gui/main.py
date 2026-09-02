import pygame
from src.display import display_game
import src.assets as assets
import src.engine_bridge as engine
import src.input as input
import src.board as board

SCREEN_WIDTH  = 800
SCREEN_HEIGHT = 800

pygame.init()

screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))

pieces_assets, square_assets, overlay_assets = assets.load_assets()
pygame.display.set_caption("Chess Engine")
pygame.display.set_icon(pygame.image.load(assets.ICON_DIR/"chess_icon.png"))

clock = pygame.time.Clock()

def main():
    running = True

    engine.init_engine(16)
    g = engine.create_game()

    selected_sq = None

    dest_squares    = set()
    capture_squares = set()

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

            elif event.type == pygame.MOUSEBUTTONDOWN:
                x, y = event.pos
                clicked_sq = input.click_square(x, y)

                selected_sq = input.select_square(g, clicked_sq)

                if selected_sq is not None:
                    dest_squares, capture_squares = input.extract_dests(g, selected_sq)
                else:
                    dest_squares    = set()
                    capture_squares = set()

        # --------------------------------------------------

        screen.fill((30, 30, 30))

        engine.new_game(g)
        engine.load_fen(g, "r1bq1rk1/pp2pp1p/2np2p1/2n5/P2bPP2/N1P2N2/1PB3PP/R1B1QRK1 w - - 0 1")

        # --------------------------------------------------

        check_sq = board.get_check_square(g)

        display_game(
            screen, 
            g, 
            selected_sq, 
            check_sq, 
            dest_squares, 
            capture_squares, 
            square_assets, 
            pieces_assets, 
            overlay_assets
        )

        # --------------------------------------------------

        pygame.display.flip()
        clock.tick(60)


    engine.destroy_game(g)
    engine.shutdown_engine()

    pygame.quit()


if __name__ == "__main__":
    main()