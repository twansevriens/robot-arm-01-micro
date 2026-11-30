
// Servo calibration station V1
// Bottom plate

$fn = 180;

// Base
base_diameter = 145;
base_thickness = 3;

// Locating features
clearance = 0.2;
wall_thickness = 2;
wall_height = 3;

// Servo holder
holder_length = 42;
holder_width = 24;
shaft_offset = 5.2;
cable_opening = 9;

// Ring legs
leg_diameter = 10;
leg_radius = 57;
leg_count = 4;

module leg_socket() {
    difference() {
        cylinder(
            h = wall_height,
            d = leg_diameter
                + 2 * clearance
                + 2 * wall_thickness
        );

        translate([0, 0, -0.1])
            cylinder(
                h = wall_height + 0.2,
                d = leg_diameter + 2 * clearance
            );
    }
}

module holder_socket() {

    l = holder_length + 2 * clearance;
    w = holder_width + 2 * clearance;

    difference() {

        translate([
            -l/2 - wall_thickness,
            -w/2 - wall_thickness,
            0
        ])
            cube([
                l + 2 * wall_thickness,
                w + 2 * wall_thickness,
                wall_height
            ]);

        translate([-l/2, -w/2, -0.1])
            cube([l, w, wall_height + 0.2]);

        // Cable exit on shaft side
        translate([l/2 - 0.1,
                   -cable_opening/2,
                   -0.1])
            cube([
                wall_thickness + 0.2,
                cable_opening,
                wall_height + 0.2
            ]);
    }
}

module calibration_base() {

    cylinder(
        h = base_thickness,
        d = base_diameter
    );

    translate([-shaft_offset, 0, base_thickness])
        holder_socket();

    for (i = [0 : leg_count - 1]) {
        rotate([0, 0, i * 360 / leg_count + 45])
            translate([leg_radius, 0, base_thickness])
                leg_socket();
    }
}

calibration_base();
