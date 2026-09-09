import src.engine as engine
from src.engine import Square, PieceColor, PieceType, PositionStatus
from src.board import get_orient_file, get_orient_rank, file_of, rank_of, get_sq

# --------------------------------------------------

SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

# --------------------------------------------------

def display_game(screen, game, ui_state, pos_status, game_assets):
    
    display_squares (screen, ui_state, pos_status, game_assets.squares)

    display_labels  (screen, ui_state.orientation, game_assets.labels)

    display_pieces  (screen, game, ui_state.orientation, game_assets.pieces)

    display_overlays(screen, ui_state, game_assets.overlays)

    display_results (screen, game, pos_status, ui_state.orientation, game_assets.results)

    if len(ui_state.promo_moves) > 0:
        display_promotion(screen, engine.get_side_to_move(game), ui_state, game_assets.promo)


def display_squares(screen, ui_state, pos_status, square_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            # --------------------------------------------------

            sq = get_sq(file, rank)

            if sq == ui_state.selected_sq:
                sq_state = "active"
            elif sq == ui_state.check_sq:
                sq_state = "check"
            else:
                sq_state = "normal"

            # --------------------------------------------------

            if pos_status == PositionStatus.POSITION_CHECKMATE:
                sq_state = "normal"

            if len(ui_state.prev_moves) > 0 and (sq == ui_state.prev_moves[-1].from_sq or sq == ui_state.prev_moves[-1].to_sq):
                sq_state = "prev"

            # --------------------------------------------------

            orient_rank = get_orient_rank(rank, ui_state.orientation)
            orient_file = get_orient_file(file, ui_state.orientation)

            x = orient_file * SQUARE_SIZE
            y = orient_rank * SQUARE_SIZE
            
            screen.blit(square_assets[sq_color][sq_state], (x, y))


def display_labels(screen, orientation, label_assets):
    for rank in range(0, 8):
        orient_rank = get_orient_rank(rank, orientation)

        # --------------------------------------------------

        label_color = "light" if orient_rank % 2 == 0 else "dark"
        label_variant = str(rank + 1)

        # --------------------------------------------------

        y = orient_rank * SQUARE_SIZE

        screen.blit(label_assets[label_color][label_variant], (0, y))
    

    for file in range(0, 8):
        orient_file = get_orient_file(file, orientation)

        # --------------------------------------------------

        label_color = "dark" if orient_file % 2 == 0 else "light"
        label_variant = chr(ord('a') + file)

        # --------------------------------------------------

        x = orient_file * SQUARE_SIZE

        screen.blit(label_assets[label_color][label_variant], (x, 7 * SQUARE_SIZE))


def display_pieces(screen, game, orientation, piece_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = get_sq(file, rank)
            piece = engine.get_piece(game, sq)

            # --------------------------------------------------

            orient_rank = get_orient_rank(rank, orientation)
            orient_file = get_orient_file(file, orientation)

            if piece.color != PieceColor.NO_COLOR and piece.type != PieceType.NO_TYPE:
                x = orient_file * SQUARE_SIZE
                y = orient_rank * SQUARE_SIZE
                
                screen.blit(piece_assets[piece.color][piece.type], (x, y))


def display_overlays(screen, ui_state, overlay_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = get_sq(file, rank)

            overlay_type = None

            # --------------------------------------------------

            if sq in ui_state.capture_sqs:
                overlay_type = "capture"
            elif sq in ui_state.quiet_sqs:
                overlay_type = "move"

            # --------------------------------------------------

            if overlay_type is not None:
                orient_rank = get_orient_rank(rank, ui_state.orientation)
                orient_file = get_orient_file(file, ui_state.orientation)

                x = orient_file * SQUARE_SIZE
                y = orient_rank * SQUARE_SIZE

                screen.blit(overlay_assets[overlay_type], (x, y))


def display_results(screen, game, pos_status, orientation, result_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = get_sq(file, rank)
            piece = engine.get_piece(game, sq)

            result_type = None

            # --------------------------------------------------

            if pos_status == PositionStatus.POSITION_CHECKMATE:
                if piece.type == PieceType.KING:
                    if piece.color == engine.get_side_to_move(game):
                        result_type = "loser"
                    else:
                        result_type = "winner"
            elif pos_status in (PositionStatus.POSITION_STALEMATE, PositionStatus.POSITION_DRAW):
                if piece.type == PieceType.KING:
                    result_type = "draw"

            # --------------------------------------------------

            if result_type is not None:
                orient_rank = get_orient_rank(rank, orientation)
                orient_file = get_orient_file(file, orientation)

                x = orient_file * SQUARE_SIZE
                y = orient_rank * SQUARE_SIZE

                screen.blit(result_assets[result_type], (x, y))


def display_promotion(screen, side_to_move, ui_state, promo_assets):
    promo_sq = ui_state.promo_moves[0].to_sq

    promo_file = file_of(promo_file)
    promo_rank = rank_of(promo_sq)

    # --------------------------------------------------

    sq_color = "dark" if (promo_rank + promo_file) % 2 == 0 else "light"

    # --------------------------------------------------

    orient_file = get_orient_file(promo_file, ui_state.orientation)
    orient_rank = get_orient_rank(promo_rank, ui_state.orientation)

    x = orient_file * SQUARE_SIZE
    y = orient_rank * SQUARE_SIZE

    if orient_rank == 7:
        y -= 3 * SQUARE_SIZE
    
    screen.blit(promo_assets[sq_color][side_to_move], (x, y))