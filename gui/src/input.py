import src.engine as engine
from src.engine import Square, PieceColor, PieceType, Move
from src.display import SQUARE_SIZE

MAX_MOVE_COUNT = 256

def click_square(x, y):
    file = x // SQUARE_SIZE
    rank = 7 - (y // SQUARE_SIZE)

    return Square(rank * 8 + file)


def select_square(game, clicked_square):
    curr_piece = engine.get_piece(game, clicked_square)

    if curr_piece.color == engine.get_side_to_move(game):
        return clicked_square
    else:
        return None


def get_piece_moves(game, selected_sq):
    MoveList = Move * MAX_MOVE_COUNT

    move_list = MoveList()
    move_count = engine.get_legal_moves(game, move_list)

    piece_moves = []

    for i in range(0, move_count):
        move = move_list[i]

        if move.from_sq == selected_sq:
            piece_moves.append(move)

    return piece_moves[:move_count]


def extract_squares(piece_moves):
    quiet_sqs   = set()
    capture_sqs = set()

    for move in piece_moves:
        if move.captured.color != PieceColor.NO_COLOR and move.captured.type != PieceType.NO_TYPE:
            capture_sqs.add(Square(move.to_sq))
        else:
            quiet_sqs.add(Square(move.to_sq))

    return quiet_sqs, capture_sqs


def select_move(piece_moves, destination_square):
    for move in piece_moves:
        if move.to_sq == destination_square:
            return move

    return None


def update_ui_state(game, ui_state, clicked_sq):
    move = None
    
    if ui_state.selected_sq is None:
        ui_state.quiet_sqs   = set()
        ui_state.capture_sqs = set()

        ui_state.selected_sq = select_square(game, clicked_sq)

        if ui_state.selected_sq is not None:
            piece_moves = get_piece_moves(game, ui_state.selected_sq)
            ui_state.quiet_sqs, ui_state.capture_sqs = extract_squares(piece_moves)
    else:
        piece_moves = get_piece_moves(game, ui_state.selected_sq)
        move = select_move(piece_moves, clicked_sq)
        
        ui_state.selected_sq = None
        ui_state.quiet_sqs   = set()
        ui_state.capture_sqs = set()

    return move