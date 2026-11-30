
$fn = 48;

pointer_radius = 65;
pointer_thickness = 1.2;

mount_start = 2.5;
mount_end = 15.8;

mount_width_start = 6;
mount_width_end = 5;
tip_width = 0.5;

hole_diameter = 1.2;
hole_positions = [4.5, 14.5];

module calibration_pointer() {
    difference() {
        linear_extrude(height = pointer_thickness)
            polygon(points = [
                [mount_start, -mount_width_start/2],
                [mount_end, -mount_width_end/2],
                [pointer_radius, -tip_width/2],
                [pointer_radius, tip_width/2],
                [mount_end, mount_width_end/2],
                [mount_start, mount_width_start/2]
            ]);

        for (x = hole_positions)
            translate([x, 0, -0.1])
                cylinder(
                    h = pointer_thickness + 0.2,
                    d = hole_diameter
                );
    }
}

calibration_pointer();
