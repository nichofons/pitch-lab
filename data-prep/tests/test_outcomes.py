from pitchlab_data.outcomes import CLASS_ORDER, Outcome


def test_class_order_is_stable():
    assert [c.value for c in CLASS_ORDER] == [
        "ball",
        "called_strike",
        "swinging_strike",
        "foul",
        "in_play",
        "hit_by_pitch",
    ]


def test_outcomes_serialize_as_plain_strings():
    assert f"{Outcome.FOUL}" == "foul"
