(Exported by FreeCAD)
(Post Processor: grbl_post)
(Output Time:2026-05-18 20:19:43.959452)
(Begin preamble)
G17 G90
G21
(Begin operation: Fixture)
(Path: Fixture)
G54
(Finish operation: Fixture)
(Begin operation: TC: ug1.5-9.5)
(Path: TC: ug1.5-9.5)
(TC: ug1.5-9.5)
(Begin toolchange)
( M6 T15 )
M3 S12000
(Finish operation: TC: ug1.5-9.5)
(Begin operation: Profile004)
(Path: Profile004)
(Profile004)
(Compensated Tool Path. Diameter: 1.5)
G0 Z5.000
G0 X70.065 Y35.065
G0 Z3.000
G1 X70.065 Y35.065 Z-1.960 F100.000
G2 X71.750 Y31.000 Z-1.960 I-4.068 J-4.068 K0.000 F75.000
G1 X71.750 Y6.000 Z-1.960 F75.000
G2 X66.000 Y0.250 Z-1.960 I-5.753 J0.003 K0.000 F75.000
G1 X6.000 Y0.250 Z-1.960 F75.000
G2 X0.250 Y6.000 Z-1.960 I0.003 J5.753 K0.000 F75.000
G1 X0.250 Y31.000 Z-1.960 F75.000
G2 X6.000 Y36.750 Z-1.960 I5.753 J-0.003 K0.000 F75.000
G1 X66.000 Y36.750 Z-1.960 F75.000
G2 X70.065 Y35.065 Z-1.960 I-0.003 J-5.753 K0.000 F75.000
G0 Z5.000
G0 Z5.000
(Finish operation: Profile004)
(Begin postamble)
M5
G17 G90
M2
