import pygame
from src.display import display_game
import src.assets as assets

import src.engine as engine
from src.engine import PositionStatus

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
    engine.load_fen(g, "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1")

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

            elif event.type == pygame.MOUSEBUTTONDOWN:
                if not ui_state.game_over:
                    move = input.handle_click(g, event.pos, ui_state)

                    if move is not None:
                        engine.make_move(g, move)

                        ui_state.quiet_sqs   = set()
                        ui_state.capture_sqs = set()
                        ui_state.selected_sq = None

                        ui_state.prev_move   = move
                        ui_state.game_over   = board.is_game_over(engine.get_position_status(g))

        # --------------------------------------------------

        screen.fill((30, 30, 30))

        # --------------------------------------------------

        position_status = engine.get_position_status(g)

        ui_state.check_sq = board.get_check_sq(g)
        display_game(screen, g, ui_state, position_status, game_assets)

        # --------------------------------------------------

        pygame.display.flip()
        clock.tick(60)

    engine.destroy_game(g)
    engine.shutdown_engine()

    pygame.quit()


if __name__ == "__main__":
    main()