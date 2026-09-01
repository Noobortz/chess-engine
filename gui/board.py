from assets import load_assets
import engine_bridge as engine

SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

def displayBoard(screen, squares):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE

            if rank == 0 and file == 0:
                sq_variant = "a1"
            elif rank == 0:
                sq_variant = chr(ord("a") + file)
            elif file == 0:
                sq_variant = str(rank + 1)
            else:
                sq_variant = "default"
                
            sq_state = "normal"
            
            screen.blit(squares[sq_color][sq_state][sq_variant], (x, y))


def displayPieces(screen, game, pieces):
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

        screen.blit(pieces[color][type], (x, y))