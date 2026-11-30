
/*
 * Robot Arm Project
 * SG90 Servo Holder
 * Version 0.1
 * All dimensions in mm
 */

// Measured servo dimensions
servo_width = 12.2;
servo_length = 22.8;
servo_height = 22.3;
servo_total_height = 32.0;

shaft_offset = 6.2;

tab_length = 32.2;
tab_thickness = 2.5;
tab_top = 18.5;

// Manufacturing parameters
clearance = 0.2;
base_thickness = 3;
support_length = 6;
support_width = 16;

// Calculated dimensions
opening_length = servo_length + 2 * clearance;
opening_width = servo_width + 2 * clearance;

support_height = tab_top - tab_thickness;

base_length = 42;
base_width = 24;

$fn = 48;

module servo_holder() {

    // Base plate
    translate([-base_length/2, -base_width/2, 0])
        cube([base_length, base_width, base_thickness]);

    // Left support
    translate([
        -opening_length/2 - support_length,
        -support_width/2,
        base_thickness
    ])
        cube([
            support_length,
            support_width,
            support_height
        ]);

    // Right support
    translate([
        opening_length/2,
        -support_width/2,
        base_thickness
    ])
        cube([
            support_length,
            support_width,
            support_height
        ]);
}

servo_holder();
