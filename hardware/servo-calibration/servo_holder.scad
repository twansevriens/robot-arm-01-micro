
// SG90 Servo Holder V0.2
// All dimensions in mm

// Measured servo dimensions
servo_width = 12.2;
servo_length = 22.8;
servo_height = 22.3;
servo_total_height = 32;

shaft_offset = 6.2;

tab_length = 32.2;
tab_thickness = 2.5;
tab_top = 18.5;

cable_height = 6.6;
cable_width = 3.7;

// Manufacturing parameters
clearance = 0.2;
bottom_clearance = 0.5;
base_thickness = 3;
wall_thickness = 2;
support_length = 6;
pilot_diameter = 1.6;

// Calculated dimensions
opening_length = servo_length + 2 * clearance;
opening_width = servo_width + 2 * clearance;

support_height =
    tab_top - tab_thickness + bottom_clearance;

support_width = opening_width + 2 * wall_thickness;

base_length = 42;
base_width = 24;

channel_width = 5;
channel_height = 9;

$fn = 48;

module servo_holder() {
    difference() {
        union() {

            // Base plate
            translate([-base_length/2, -base_width/2, 0])
                cube([base_length, base_width, base_thickness]);

            // End supports
            for (side = [-1, 1]) {
                translate([
                    side * (opening_length/2 + support_length/2)
                        - support_length/2,
                    -support_width/2,
                    base_thickness
                ])
                    cube([
                        support_length,
                        support_width,
                        support_height
                    ]);
            }

            // Lateral retaining walls
            for (side = [-1, 1]) {
                translate([
                    -opening_length/2,
                    side * (opening_width/2 + wall_thickness/2)
                        - wall_thickness/2,
                    base_thickness
                ])
                    cube([
                        opening_length,
                        wall_thickness,
                        10
                    ]);
            }
        }

        // Cable channels
    translate([
        -base_length/2 - 1,
        -channel_width/2,
        base_thickness
    ])
        cube([
            base_length + 2,
            channel_width,
            channel_height
        ]);

        // Mounting screw pilot holes
        for (side = [-1, 1]) {
            translate([
                side * (tab_length/2 - 1),
                0,
                base_thickness + support_height - 5
            ])
                cylinder(h = 6, d = pilot_diameter);
        }
        // Open vertical cable insertion slot
translate([
    opening_length/2 - 0.1,
    -channel_width/2,
    base_thickness - 0.1
])
    cube([
        support_length + 1,
        channel_width,
        support_height + 1
    ]);
    }
}

servo_holder();
