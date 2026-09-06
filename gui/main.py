import pygame
from src.display import display_game
import src.assets as assets
import src.engine as engine
import src.input as input
import src.board as board
from src.state import UIState, reset_ui_state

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

    position_status = engine.get_position_status(g)

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

            elif event.type == pygame.MOUSEBUTTONDOWN:
                if not ui_state.game_over:
                    move = input.handle_click(g, event.pos, ui_state)

                    if move is not None:
                        engine.make_move(g, move)

                        position_status = engine.get_position_status(g)

                        reset_ui_state(ui_state)
                        ui_state.prev_moves.append(move)
                        ui_state.game_over   = board.is_game_over(engine.get_position_status(g))

            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_r:
                    ui_state.orientation = board.flip_color(ui_state.orientation)

                elif event.key == pygame.K_n:
                    engine.new_game(g)

                    reset_ui_state(ui_state)
                    ui_state.prev_moves  = list()
                    ui_state.game_over   = False

                elif event.key == pygame.K_u and len(ui_state.prev_moves) > 0:
                    engine.unmake_move(g)

                    ui_state.prev_moves.pop()

        # --------------------------------------------------

        screen.fill((30, 30, 30))

        # --------------------------------------------------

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