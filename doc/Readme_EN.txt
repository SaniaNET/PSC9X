PSC9X - Photo Scenery Converter FS9 to FSX v0.3.1
=================================================

The utility "Photo Scenery Converter FS9 to FSX" is intended for conversion of the photosceneries created initially for FS9 to the native FSX format.
Usage of the given utility increases load time speed of the scenery and increases loading speed textures during flight. Problem of black edges of coast lines are solved after conversion.

For usage of the given utility it is necessary installed FSX SDK, or, at least, the utility resample.exe from its set. There is a possibility of a resampling with use of the built-in resample.exe utility.

Restrictions of the given version:
----------------------------------
- are supported only MSFS BMP-tiles with DXT1, DXT3, DXT5 compression and 8-bit indexed BMP-tiles;
- not all exceptional situations are processed.

Lacks:
------
- In some places at water, probably, will "appear through" default scenery and/or coast lines (the solution is planned to find in one of the future versions).

Usage of the given version of the utility allows converting almost all France VFR photosceneries. At present is checked conversion of sceneries FlightAlpes Nord, FlightAlpes Sud, FlightCorse, FlightRiviera, La Martinique. Checked conversion of sceneries LLH5-Courchevel and LLH6-Meribel from LLH with seasonal and night textures. Checked conversion of freeware sceneries Helsinki, Vantaa and Espoo from FISD with seasonal and night textures.

The operating instruction:
--------------------------
1. Launch the utility and select in an appropriate field the directory of sources, having specified the directory "Texture" the photoscenery (for example, FSX_ROOT\Addon Scenery\FlightAlpesNordBP\Texture in case of conversion of scenery FlightAlpes Nord);
2. Go to the menu the File - Options and adjust months of seasonal textures (by default for all months the summer season is selected);
3. Specify in an appropriate field an assignment directory - a folder in which the intermediate files for the further compilation will be placed with the help resample.exe;
4. Specify the desirable size of the output photoscenery; the size is measured in QMID (LOD+2), by default 10;
5. Specify compression quality of the output photoscenery (100 - the highest quality, but the greatest size of the scenery);
6. Push button "Convert" and wait the conversion terminations;
7. After the conversion termination pass in the assignment directory, select all received .inf-files and a method drag&drop transfer to the resample.exe file, being in subdirectory Terrain SDK installed FSX SDK, and wait the terminations of compile process of fragments of the scenery. This step can be executed automatically if the corresponding option is marked in program settings;
8. Delete (or save in the separate directory for the subsequent recovery of the initial version) the files which names consist of 15 digits and ends on Su.bmp (*Su.bmp), Fa.bmp, Wi.bmp, Hw.bmp, Sp.bmp, Lm.bmp from the directory selected from step 1;
9. Delete (or save in the separate directory for the subsequent recovery of the initial version) files of a binding of the photoscenery (for scenery France VFR it is the files beginning on "img _" (img_*.bgl)) from the appropriate directory "Scenery" (for example FSX_ROOT\Addon Scenery\FlightAlpesNordBP\Scenery in case of conversion of scenery FlightAlpes Nord);
10. In the directory specified in step 9 place the bgl-files received in the directory of assignment after step 7;
11. Launch FSX and fly.

There is a possibility to eliminate defined tiles of source scenary from conversion process. For this purpose it is necessary to create the text file which each line should contain the tile name, for example 011222331001331 or 011222330120320 and to select this file in the options to the appropriate field. The given possibility will be useful, for example, at photoscenery "France VFR - FlightAlpes Nord" conversion in which "superfluous" tiles are available; the prepared file for conversion of the given photoscenario is included.

PS: Sorry for my english

https://github.com/SaniaNET/PSC9X/

(c) 2011-2025 Sania...