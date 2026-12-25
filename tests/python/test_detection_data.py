from detection_data import (
    BoundingBox,
    Detection,
    Detections,
    NormalizedBoundingBox,
)


def test_bounding_box_aliases() -> None:
    box = BoundingBox(10, 20, 30, 40)
    assert box.to_list() == [10, 20, 30, 40]
    assert box.x_left == 10 and box.y_top == 20
    box.x_left = 15
    box.y_top = 25
    assert box.x == 15 and box.y == 25

    nbox = NormalizedBoundingBox(0.1, 0.2, 0.3, 0.4)
    assert nbox.x_left == 0.1 and nbox.y_top == 0.2
    det = Detection(box=box, normalized_box=nbox, conf=0.9, class_id=2)
    dets = Detections(vec_detections=[det], fps_detection=30.0)
    assert dets.vec_detections is not None and len(dets.vec_detections) == 1
