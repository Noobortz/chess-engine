from src.assets import load_assets
import src.engine_bridge as engine

SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

def display_game(screen, game, ui_state, game_assets):
    position_status = engine.get_position_status(game)
    
    display_board  (screen, ui_state.selected_sq, ui_state.check_sq, ui_state.prev_move, position_status, game_assets.squares)
    display_pieces (screen, game, ui_state.check_sq, position_status, game_assets.pieces)
    display_overlay(screen, ui_state.quiet_sqs, ui_state.capture_sqs, game_assets.overlays)


def display_board(screen, selected_sq, check_sq, prev_move, position_status, square_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            # --------------------------------------------------

            sq = engine.Square(rank * 8 + file)

            if position_status == engine.PositionStatus.POSITION_CHECKMATE:
                if sq == check_sq:
                    sq_state = "check"
                else:
                    sq_state = "normal"
            else:
                if sq == selected_sq:
                    sq_state = "active"
                elif sq == check_sq:
                    sq_state = "check"
                else:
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


def display_pieces(screen, game, check_sq, position_status, piece_assets):
    for sq in range(engine.Square.A1, engine.Square.H8 + 1):
        piece = engine.get_piece(game, sq)

        rank = sq // 8
        file = sq % 8

        x = file * SQUARE_SIZE
        y = (7 - rank) * SQUARE_SIZE

        # --------------------------------------------------

        color = "white" if piece.color == engine.PieceColor.WHITE else "black"

        # --------------------------------------------------

        piece_type = engine.PieceType(piece.type)

        match piece_type:
            case engine.PieceType.NO_TYPE:
                continue

            case engine.PieceType.PAWN:
                type = "pawn"
            
            case engine.PieceType.KNIGHT:
                type = "knight"

            case engine.PieceType.BISHOP:
                type = "bishop"

            case engine.PieceType.ROOK:
                type = "rook"

            case engine.PieceType.QUEEN:
                type = "queen"

            case engine.PieceType.KING:
                type = "king"

        if position_status == engine.PositionStatus.POSITION_CHECKMATE and sq == check_sq:
            type = "mate"

        # --------------------------------------------------

        screen.blit(piece_assets[color][type], (x, y))


def display_overlay(screen, destination_squares, capture_sqs, overlay_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = engine.Square(rank * 8 + file)

            overlay_type = None

            if sq in capture_sqs:
                overlay_type = "capture"
            elif sq in destination_squares:
                overlay_type = "move"

            # --------------------------------------------------

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE

            if overlay_type != None:
                screen.blit(overlay_assets[overlay_type], (x, y))