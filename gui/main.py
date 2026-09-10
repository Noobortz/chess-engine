import pygame
from src.display import display_game
import src.assets as assets
import src.engine as engine
from src.engine import PieceColor, GameMode, PlayerType
import src.input as input
import src.board as board
from src.state import UIState, reset_ui_state

# --------------------------------------------------

SCREEN_WIDTH  = 800
SCREEN_HEIGHT = 800

pygame.init()

screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))

pygame.display.set_caption("Chess Engine")
pygame.display.set_icon(pygame.image.load(assets.ICON_DIR/"chess_icon.png"))

clock = pygame.time.Clock()

# --------------------------------------------------

def is_human_turn(game_config, side):
    return engine.get_player_type(game_config, side) == PlayerType.PLAYER_HUMAN


def main():
    running = True

    game_assets = assets.load_assets()
    ui_state = UIState()

    engine.init_engine(16)
    g = engine.create_game()
    game_config = engine.create_game_config()

    test = False
    test_pos = "2k4r/8/8/8/5n2/6P1/PPPPPP1P/4K2R w - - 0 1"

    if test:
        engine.load_fen(g, test_pos)
    else:
        engine.new_game(g)

    position_status = engine.get_position_status(g)
    move = None

    # --------------------------------------------------

    engine.configure_game_config(
        game_config, 
        GameMode.GAME_MODE_EVE, 
        PieceColor.WHITE, 
        3,
        3
    )

    # --------------------------------------------------

    if engine.get_game_mode(game_config) == GameMode.GAME_MODE_PVE:
        side_to_move = engine.get_side_to_move(g)
        curr_player = engine.get_player_type(game_config, side_to_move)

        ui_state.orientation = side_to_move if curr_player == PlayerType.PLAYER_HUMAN else board.flip_color(side_to_move)

    # --------------------------------------------------

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

            # --------------------------------------------------

            elif event.type == pygame.MOUSEBUTTONDOWN:
                if not ui_state.game_over and is_human_turn(game_config, engine.get_side_to_move(g)):
                    move = input.handle_click(g, event.pos, ui_state)

            # --------------------------------------------------

            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_r:
                    ui_state.orientation = board.flip_color(ui_state.orientation)

                # --------------------------------------------------

                elif event.key == pygame.K_n:
                    if test:
                        engine.load_fen(g, test_pos)
                    else:
                        engine.new_game(g)
                    
                    reset_ui_state(ui_state)
                    ui_state.prev_moves = list()
                    ui_state.game_over  = False
                    position_status     = engine.get_position_status(g)
                    move = None

                # --------------------------------------------------

                elif event.key == pygame.K_u and len(ui_state.prev_moves) >= 1:
                    if engine.get_game_mode(game_config) == GameMode.GAME_MODE_PVE:
                        engine.unmake_move(g)
                        ui_state.prev_moves.pop()

                        if len(ui_state.prev_moves) >= 1:
                            engine.unmake_move(g)
                            ui_state.prev_moves.pop()
                    else:
                        engine.unmake_move(g)
                        ui_state.prev_moves.pop()
                    
                    reset_ui_state(ui_state)
                    position_status = engine.get_position_status(g)
                    ui_state.game_over   = board.is_game_over(position_status)
                    move = None

        # --------------------------------------------------

        if not ui_state.game_over and not is_human_turn(game_config, engine.get_side_to_move(g)):
            move = engine.search_best_move(g, engine.get_player_depth(game_config, engine.get_side_to_move(g)), 10000)

        # --------------------------------------------------

        if move is not None:
            engine.make_move(g, move)

            position_status = engine.get_position_status(g)

            reset_ui_state(ui_state)
            ui_state.prev_moves.append(move)
            ui_state.game_over   = board.is_game_over(position_status)
            move = None

        # --------------------------------------------------

        screen.fill((67, 67, 67))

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