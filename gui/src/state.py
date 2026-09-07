from dataclasses import dataclass, field
from src.engine import Square, PieceColor, Move

# --------------------------------------------------

@dataclass
class UIState:
    selected_sq: Square | None = None
    check_sq   : Square | None = None
    quiet_sqs  : set = field(default_factory=set)
    capture_sqs: set = field(default_factory=set)

    prev_moves : list[Move] = field(default_factory=list)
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


def reset_ui_state(ui_state):
    ui_state.selected_sq = None
    ui_state.check_sq    = None
    ui_state.quiet_sqs   = set()
    ui_state.capture_sqs = set()
    ui_state.promo_moves = list()