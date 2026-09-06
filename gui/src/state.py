from dataclasses import dataclass, field
from src.engine import Square, PieceColor, Move

@dataclass
class UIState:
    selected_sq: Square | None = None
    check_sq   : Square | None = None
    quiet_sqs  : set = field(default_factory=set)
    capture_sqs: set = field(default_factory=set)

    prev_move  : Move | None = None
    promo_moves: list[Move] = field(default_factory=list)

    game_over  : bool = False

    orientation: PieceColor = PieceColor.WHITE


@dataclass
class Assets:
    pieces  : dict
    squares : dict
    labels  : dict
    overlays: dict
    results : dict
    promo   : dict