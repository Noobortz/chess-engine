from src.assets import load_assets
import src.engine_bridge as engine

SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

def display_game(screen, game, selected_square, check_square, dest_squares, capture_squares, square_assets, pieces_assets, overlay_assets):
    display_board(screen, selected_square, check_square, square_assets)
    display_pieces(screen, game, pieces_assets)
    display_overlay(screen, dest_squares, capture_squares, overlay_assets)


def display_board(screen, selected_square, check_square, square_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            # --------------------------------------------------

            sq = engine.Square(rank * 8 + file)

            if sq == selected_square:
                sq_state = "active"
            elif sq == check_square:
                sq_state = "check"
            else:
                sq_state = "normal"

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


def display_pieces(screen, game, pieces_assets):
    for sq in range(engine.Square.A1, engine.Square.H8 + 1):
        piece = engine.get_piece(game, sq)

        rank = sq // 8
        file = sq % 8

        x = file * SQUARE_SIZE
        y = (7 - rank) * SQUARE_SIZE

        color = "white" if piece.color == engine.PieceColor.WHITE else "black"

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

        screen.blit(pieces_assets[color][type], (x, y))


def display_overlay(screen, destination_squares, capture_squares, overlay_assets):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq = engine.Square(rank * 8 + file)

            overlay_type = None

            if sq in capture_squares:
                overlay_type = "capture"
            elif sq in destination_squares:
                overlay_type = "move"

            # --------------------------------------------------

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE

            if overlay_type != None:
                screen.blit(overlay_assets[overlay_type], (x, y))