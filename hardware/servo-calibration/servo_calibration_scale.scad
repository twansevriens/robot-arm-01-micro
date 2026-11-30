
// Servo calibration station V1
// Measurement ring

outer_diameter = 140;
inner_diameter = 88;

platform_height = 34.5;
ring_thickness = 2.5;

leg_height = platform_height - ring_thickness;
leg_diameter = 10;
leg_radius = 57;
leg_count = 4;

$fn = 180;

module measurement_ring() {
    difference() {
        cylinder(
            h = ring_thickness,
            d = outer_diameter
        );

        translate([0, 0, -0.1])
            cylinder(
                h = ring_thickness + 0.2,
                d = inner_diameter
            );
    }
}

module calibration_platform() {

    measurement_ring();

    for (i = [0 : leg_count - 1]) {
        rotate([0, 0, i * 360 / leg_count + 45])
            translate([leg_radius, 0, ring_thickness])
                cylinder(
                    h = leg_height,
                    d = leg_diameter
                );
    }
}

calibration_platform();
