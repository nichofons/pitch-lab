"""Pitch outcome classes shared by the data preparation, the models and the web app.

These are the classes the public outcome model predicts. Retrosheet records whether a pitch was put in
play but the in-play result lives in the play's event text, so v1 predicts ``IN_PLAY`` as one class.
Splitting it into out / single / extra-base hit / home run is a later model milestone.
"""

from enum import StrEnum


class Outcome(StrEnum):
    BALL = "ball"
    CALLED_STRIKE = "called_strike"
    SWINGING_STRIKE = "swinging_strike"
    FOUL = "foul"
    IN_PLAY = "in_play"
    HIT_BY_PITCH = "hit_by_pitch"


#: Fixed class order for model outputs and probability vectors. Never reorder: saved models depend on it.
CLASS_ORDER: tuple[Outcome, ...] = tuple(Outcome)
