extends "res://tests/test_base.gd"


func test_constraint_classes():
    var classes = ClassDB.get_class_list()
    assert_true(
        classes.has("VRMConstraintSimulator"),
        "VRMConstraintSimulator native module class should be compiled and registered"
    )
    test_completed = true
