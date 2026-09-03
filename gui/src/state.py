from dataclasses import dataclass, field
from src.engine_bridge import Move

@dataclass
class UIState:
    selected_sq: object = None
    check_sq   : object = None
    quiet_sqs  : set = field(default_factory=set)
    capture_sqs: set = field(default_factory=set)
    prev_move  : Move = None


@dataclass
class Assets:
    pieces  : dict
    squares : dict
    overlays: dict