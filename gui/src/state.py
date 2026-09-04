from dataclasses import dataclass, field
from src.engine import Move

@dataclass
class UIState:
    selected_sq: object = None
    check_sq   : object = None
    quiet_sqs  : set = field(default_factory=set)
    capture_sqs: set = field(default_factory=set)
    prev_move  : Move = None
    game_over  : bool = False


@dataclass
class Assets:
    pieces  : dict
    squares : dict
    overlays: dict
    results : dict