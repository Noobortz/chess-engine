import src.engine as engine
from src.engine import Square, PieceColor, PieceType, PositionStatus


SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

def display_game(screen, game, ui_state, pos_status, game_assets):
    display_board   (screen, ui_state.selected_sq, ui_state.check_sq, ui_state.prev_move, pos_status, game_assets.squares)
    display_pieces  (screen, game, game_assets.pieces)
    display_overlays(screen, ui_state.quiet_sqs, ui_state.capture_sqs, game_assets.overlays)
    display_results (screen, game, pos_status, game_assets.results)

    if len(ui_state.promo_moves) > 0:
        display_promotion(screen, ui_state.promo_moves[0].to_sq, engine.get_side_to_move(game), game_assets.promo)


def display_board(screen, selected_sq, check_sq, prev_move, pos_status, square_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            # --------------------------------------------------

            sq = Square(rank * 8 + file)

            if sq == selected_sq:
                sq_state = "active"
            elif sq == check_sq:
                sq_state = "check"
            else:
                sq_state = "normal"

            # --------------------------------------------------

            if pos_status == PositionStatus.POSITION_CHECKMATE:
                sq_state = "normal"

            if prev_move is not None and (sq == prev_move.from_sq or sq == prev_move.to_sq):
                sq_state = "prev"

            # --------------------------------------------------

            if rank == 0 and file == 0:
                sq_variant = "a1"
            elif rank == 0:
                sq_variant = chr(ord("a") + file)
            elif file == 0:
                sq_variant = str(rank + 1)
            else:
                sq_variant = "default"

            # --------------------------------------------------

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE
            
            screen.blit(square_assets[sq_color][sq_state][sq_variant], (x, y))


def display_pieces(screen, game, piece_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = Square(rank * 8 + file)
            piece = engine.get_piece(game, sq)

            # --------------------------------------------------

            color = "white" if piece.color == PieceColor.WHITE else "black"

            # --------------------------------------------------

            piece_type = PieceType(piece.type)

            match piece_type:
                case PieceType.NO_TYPE:
                    continue

                case PieceType.PAWN:
                    type = "pawn"
                
                case PieceType.KNIGHT:
                    type = "knight"

                case PieceType.BISHOP:
                    type = "bishop"

                case PieceType.ROOK:
                    type = "rook"

                case PieceType.QUEEN:
                    type = "queen"

                case PieceType.KING:
                    type = "king"

            # --------------------------------------------------

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE

            screen.blit(piece_assets[color][type], (x, y))


def display_overlays(screen, dest_sqs, capture_sqs, overlay_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = Square(rank * 8 + file)

            overlay_type = None

            # --------------------------------------------------

            if sq in capture_sqs:
                overlay_type = "capture"
            elif sq in dest_sqs:
                overlay_type = "move"

            # --------------------------------------------------

            if overlay_type != None:
                x = file * SQUARE_SIZE
                y = (7 - rank) * SQUARE_SIZE

                screen.blit(overlay_assets[overlay_type], (x, y))


def display_results(screen, game, pos_status, result_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = Square(rank * 8 + file)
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

            if result_type != None:
                x = file * SQUARE_SIZE
                y = (7 - rank) * SQUARE_SIZE

                screen.blit(result_assets[result_type], (x, y))


def display_promotion(screen, promo_sq, side_to_move, promo_assets):
    file = promo_sq % 8
    rank = promo_sq // 8

    sq_color = "dark" if (rank + file) % 2 == 0 else "light"
    side = "white" if side_to_move == PieceColor.WHITE else "black"

    x = file * SQUARE_SIZE
    y = (7 - rank) * SQUARE_SIZE

    if side_to_move == PieceColor.BLACK:
        y -= 3 * SQUARE_SIZE
    
    screen.blit(promo_assets[sq_color][side], (x, y))