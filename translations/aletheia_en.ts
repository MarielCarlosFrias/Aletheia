<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en">
<context>
  <name>src/cli/main_cli.cpp</name>
  <message>
    <location filename="src/cli/main_cli.cpp" line="124"/>
    <source>Invalid value for %1: </source>
    <translation>Invalid value for %1: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="137"/>
    <source>Offline image background removal.</source>
    <translation>Offline image background removal.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="141"/>
    <source>Show this help.</source>
    <translation>Show this help.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="144"/>
    <source>Show the version.</source>
    <translation>Show the version.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="147"/>
    <source>Output path or directory (default: _rembg_output for folders; next to the input for a single file).</source>
    <translation>Output path or directory (default: _rembg_output for folders; next to the input for a single file).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="148"/>
    <source>path</source>
    <translation>path</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="151"/>
    <source>Path to the ONNX model.</source>
    <translation>Path to the ONNX model.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="152"/>
    <source>model.onnx</source>
    <translation>model.onnx</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="155"/>
    <source>Maximum input image size in megapixels (0 = no limit).</source>
    <translation>Maximum input image size in megapixels (0 = no limit).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="156"/>
    <source>N</source>
    <translation>N</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="159"/>
    <source>Output format (png, jpg, webp).</source>
    <translation>Output format (png, jpg, webp).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="160"/>
    <source>format</source>
    <translation>format</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="164"/>
    <source>Number of images processed in parallel (1 = sequential).</source>
    <translation>Number of images processed in parallel (1 = sequential).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="170"/>
    <source>JPEG/WebP quality (1-100).</source>
    <translation>JPEG/WebP quality (1-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="174"/>
    <source>PNG compression (0-9; 0 means no compression).</source>
    <translation>PNG compression (0-9; 0 means no compression).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="178"/>
    <source>Alpha threshold (0-255).</source>
    <translation>Alpha threshold (0-255).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="182"/>
    <source>Make pixels below the alpha threshold transparent.</source>
    <translation>Make pixels below the alpha threshold transparent.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="185"/>
    <source>Edge refinement intensity (0-100).</source>
    <translation>Edge refinement intensity (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="189"/>
    <source>Add a sticker outline.</source>
    <translation>Add a sticker outline.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="192"/>
    <source>Sticker outline width (1-50 px).</source>
    <translation>Sticker outline width (1-50 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="196"/>
    <source>Sticker outline color (#RRGGBB).</source>
    <translation>Sticker outline color (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="197"/>
    <source>color</source>
    <translation>color</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="200"/>
    <source>Add a drop shadow.</source>
    <translation>Add a drop shadow.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="203"/>
    <source>Shadow blur (0-80 px).</source>
    <translation>Shadow blur (0-80 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="207"/>
    <source>Horizontal shadow offset (-100 to 100).</source>
    <translation>Horizontal shadow offset (-100 to 100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="211"/>
    <source>Vertical shadow offset (-100 to 100).</source>
    <translation>Vertical shadow offset (-100 to 100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="215"/>
    <source>Shadow opacity (0-100).</source>
    <translation>Shadow opacity (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="219"/>
    <source>Solid output background (#RRGGBB).</source>
    <translation>Solid output background (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="223"/>
    <source>Final size: WIDTH or WIDTHxHEIGHT.</source>
    <translation>Final size: WIDTH or WIDTHxHEIGHT.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="224"/>
    <source>WxH</source>
    <translation>WxH</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="227"/>
    <source>Final rotation (0, 90, 180 or 270 degrees).</source>
    <translation>Final rotation (0, 90, 180 or 270 degrees).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="231"/>
    <source>Normalized crop: x,y,width,height.</source>
    <translation>Normalized crop: x,y,width,height.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="232"/>
    <source>x,y,w,h</source>
    <translation>x,y,w,h</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="235"/>
    <source>Color removal instead of AI (#RRGGBB).</source>
    <translation>Color removal instead of AI (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="239"/>
    <source>Chroma key tolerance (0-100).</source>
    <translation>Chroma key tolerance (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="243"/>
    <source>Remove only color connected to the image borders.</source>
    <translation>Remove only color connected to the image borders.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="246"/>
    <source>Disable hard Pixel Art edges.</source>
    <translation>Disable hard Pixel Art edges.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="249"/>
    <source>Chroma key despill (0-100).</source>
    <translation>Chroma key despill (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="253"/>
    <source>Mask feather radius (0-5 px).</source>
    <translation>Mask feather radius (0-5 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="257"/>
    <source>Do not copy EXIF, GPS or other metadata.</source>
    <translation>Do not copy EXIF, GPS or other metadata.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="260"/>
    <source>Mirror horizontally.</source>
    <translation>Mirror horizontally.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="263"/>
    <source>Mirror vertically.</source>
    <translation>Mirror vertically.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="266"/>
    <source>Crop transparent margins around the subject.</source>
    <translation>Crop transparent margins around the subject.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="269"/>
    <source>Background image file (PNG/JPG).</source>
    <translation>Background image file (PNG/JPG).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="270"/>
    <source>image</source>
    <translation>image</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="273"/>
    <source>Blurred original as background (radius 0-80 px).</source>
    <translation>Blurred original as background (radius 0-80 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="274"/>
    <source>radius</source>
    <translation>radius</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="277"/>
    <source>Preset: standard, ecommerce, sticker or portrait.</source>
    <translation>Preset: standard, ecommerce, sticker or portrait.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="278"/>
    <source>name</source>
    <translation>name</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="281"/>
    <source>Expand (+) or shrink (-) the alpha mask edge (-20 to 20 px).</source>
    <translation>Expand (+) or shrink (-) the alpha mask edge (-20 to 20 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="323"/>
    <source>input</source>
    <translation>input</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="324"/>
    <source>Image file or directory.</source>
    <translation>Image file or directory.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="326"/>
    <source>output</source>
    <translation>output</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="327"/>
    <source>Output directory (optional).</source>
    <translation>Output directory (optional).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="328"/>
    <source>[output]</source>
    <translation>[output]</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="330"/>
    <source>model</source>
    <translation>model</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="331"/>
    <source>ONNX model (optional).</source>
    <translation>ONNX model (optional).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="332"/>
    <source>[model.onnx]</source>
    <translation>[model.onnx]</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="336"/>
    <source>
Examples:
  aletheia_cli ~/pictures ~/output
  aletheia_cli photo.png -o photo_rembg.png
  aletheia_cli ~/pictures --model u2net.onnx
  aletheia_cli ~/pictures -f jpg --quality 92 -j 4
  aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80
  aletheia_cli photo.png --resize 1000x1000 --rotate 90
</source>
    <translation>
Examples:
  aletheia_cli ~/pictures ~/output
  aletheia_cli photo.png -o photo_rembg.png
  aletheia_cli ~/pictures --model u2net.onnx
  aletheia_cli ~/pictures -f jpg --quality 92 -j 4
  aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80
  aletheia_cli photo.png --resize 1000x1000 --rotate 90
</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="359"/>
    <source>The input file or folder is required.</source>
    <translation>The input file or folder is required.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="366"/>
    <source>Too many arguments. Use --help for usage.</source>
    <translation>Too many arguments. Use --help for usage.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="389"/>
    <source>The model must end in .onnx: </source>
    <translation>The model must end in .onnx: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="400"/>
    <source>Input does not exist: </source>
    <translation>Input does not exist: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="433"/>
    <source>use standard, ecommerce, sticker or portrait.</source>
    <translation>use standard, ecommerce, sticker or portrait.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="442"/>
    <source>Invalid output format: </source>
    <translation>Invalid output format: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="444"/>
    <source>Use png, jpg or webp.</source>
    <translation>Use png, jpg or webp.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="453"/>
    <source>use an integer &gt;= 0 (0 = no limit).</source>
    <translation>use an integer &gt;= 0 (0 = no limit).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="461"/>
    <source>use an integer between 1 and 100.</source>
    <translation>use an integer between 1 and 100.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="470"/>
    <source>use an integer between 0 and 9.</source>
    <translation>use an integer between 0 and 9.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="478"/>
    <source>use an integer between 0 and 255.</source>
    <translation>use an integer between 0 and 255.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="489"/>
    <source>use an integer between 0 and 100.</source>
    <translation>use an integer between 0 and 100.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="500"/>
    <source>use an integer between 1 and 50.</source>
    <translation>use an integer between 1 and 50.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="506"/>
    <source>use a #RRGGBB color.</source>
    <translation>use a #RRGGBB color.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="523"/>
    <source>Invalid values for shadow options.</source>
    <translation>Invalid values for shadow options.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="539"/>
    <source>Background options are mutually exclusive.</source>
    <translation>Background options are mutually exclusive.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="561"/>
    <source>use an existing image file.</source>
    <translation>use an existing image file.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="572"/>
    <source>use an integer between 0 and 80.</source>
    <translation>use an integer between 0 and 80.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="583"/>
    <source>use WIDTH or WIDTHxHEIGHT.</source>
    <translation>use WIDTH or WIDTHxHEIGHT.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="593"/>
    <source>use 0, 90, 180 or 270.</source>
    <translation>use 0, 90, 180 or 270.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="602"/>
    <source>use normalized x,y,width,height.</source>
    <translation>use normalized x,y,width,height.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="616"/>
    <source>use an integer between -20 and 20.</source>
    <translation>use an integer between -20 and 20.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="653"/>
    <source>use an integer between 0 and 5.</source>
    <translation>use an integer between 0 and 5.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="665"/>
    <source>Chroma Key options require --chroma-key.</source>
    <translation>Chroma Key options require --chroma-key.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="673"/>
    <source>Invalid number of jobs: </source>
    <translation>Invalid number of jobs: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="675"/>
    <source>. Use an integer &gt;= 1.</source>
    <translation>. Use an integer &gt;= 1.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="684"/>
    <source>Model not found: </source>
    <translation>Model not found: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="694"/>
    <source>Input: </source>
    <translation>Input: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="697"/>
    <source>Model: </source>
    <translation>Model: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="700"/>
    <source>Output: </source>
    <translation>Output: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="728"/>
    <source>The output cannot overwrite the input file.</source>
    <translation>The output cannot overwrite the input file.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="737"/>
    <source>Batch interrupted: </source>
    <translation>Batch interrupted: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="739"/>
    <source>Cancelled by user: </source>
    <translation>Cancelled by user: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="740"/>
    <source>Completed: </source>
    <translation>Completed: </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="744"/>
    <source>errors</source>
    <translation>errors</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="747"/>
    <source>Errors:</source>
    <translation>Errors:</translation>
  </message>
</context>
<context>
  <name>src/core/batchprocessor.cpp</name>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="58"/>
    <source>Cancelled by user</source>
    <translation>Cancelled by user</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="70"/>
    <source>Image exceeds the size limit (%1 MP &gt; %2 MP).</source>
    <translation>Image exceeds the size limit (%1 MP &gt; %2 MP).</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="81"/>
    <source>Failed to load the image</source>
    <translation>Failed to load the image</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="109"/>
    <source>model unavailable</source>
    <translation>model unavailable</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="125"/>
    <source>Failed to save the image</source>
    <translation>Failed to save the image</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="135"/>
    <source>Model failure: %1</source>
    <translation>Model failure: %1</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="141"/>
    <source>Unknown model failure.</source>
    <translation>Unknown model failure.</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="154"/>
    <source>Input directory does not exist: </source>
    <translation>Input directory does not exist: </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="163"/>
    <source>Output path exists and is not a directory: </source>
    <translation>Output path exists and is not a directory: </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="170"/>
    <source>Could not create output directory: </source>
    <translation>Could not create output directory: </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="206"/>
    <source>This build does not support the requested format: </source>
    <translation>This build does not support the requested format: </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="221"/>
    <source>No images found in: </source>
    <translation>No images found in: </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="227"/>
    <source>Processing </source>
    <translation>Processing </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="229"/>
    <source> images...</source>
    <translation> images...</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="369"/>
    <source>Input file does not exist: </source>
    <translation>Input file does not exist: </translation>
  </message>
</context>
<context>
  <name>src/core/modelmanager.cpp</name>
  <message>
    <location filename="src/core/modelmanager.cpp" line="39"/>
    <source>Installed ✓</source>
    <translation>Installed ✓</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="41"/>
    <source>Incomplete</source>
    <translation>Incomplete</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="43"/>
    <source>Corrupt</source>
    <translation>Corrupt</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="47"/>
    <source>Available</source>
    <translation>Available</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="56"/>
    <source>Download</source>
    <translation>Download</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="57"/>
    <source>Cancel</source>
    <translation>Cancel</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="58"/>
    <source>Delete from disk</source>
    <translation>Delete from disk</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="60"/>
    <source>Models are stored in: </source>
    <translation>Models are stored in: </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="68"/>
    <source>Model catalog</source>
    <translation>Model catalog</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="72"/>
    <source>Larger models produce better cutouts (especially hair and fine edges), but take longer to process. Choose, download and the model becomes available in the Editor tab and in the CLI. All over HTTPS, with integrity checks when available.</source>
    <translation>Larger models produce better cutouts (especially hair and fine edges), but take longer to process. Choose, download and the model becomes available in the Editor tab and in the CLI. All over HTTPS, with integrity checks when available.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="82"/>
    <source>Model</source>
    <translation>Model</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="83"/>
    <source>Use case</source>
    <translation>Use case</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="84"/>
    <source>Size</source>
    <translation>Size</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="85"/>
    <source>Status</source>
    <translation>Status</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="104"/>
    <source>Refresh</source>
    <translation>Refresh</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="156"/>
    <source>U²-Netp — fast</source>
    <translation>U²-Netp — fast</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="157"/>
    <source>Lightweight model (~4.6 MB), ideal for testing and weaker machines. It is the program's default model.</source>
    <translation>Lightweight model (~4.6 MB), ideal for testing and weaker machines. It is the program's default model.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="160"/>
    <source>Quick tests, weaker machines</source>
    <translation>Quick tests, weaker machines</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="162"/>
    <source>Silueta — balanced</source>
    <translation>Silueta — balanced</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="163"/>
    <source>Compressed U²-Net (~43 MB): quality close to the full model with a 4x smaller download.</source>
    <translation>Compressed U²-Net (~43 MB): quality close to the full model with a 4x smaller download.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="166"/>
    <source>Balanced quality and size</source>
    <translation>Balanced quality and size</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="168"/>
    <source>U²-Net — maximum quality</source>
    <translation>U²-Net — maximum quality</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="169"/>
    <source>Full model (~176 MB). Best general segmentation; slower on CPU.</source>
    <translation>Full model (~176 MB). Best general segmentation; slower on CPU.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="171"/>
    <source>Best general quality</source>
    <translation>Best general quality</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="173"/>
    <source>U²-Net Human Seg — people</source>
    <translation>U²-Net Human Seg — people</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="174"/>
    <source>Specialized in people (~176 MB): portraits, group photos and footage with humans.</source>
    <translation>Specialized in people (~176 MB): portraits, group photos and footage with humans.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="176"/>
    <source>People and portraits</source>
    <translation>People and portraits</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="178"/>
    <source>ISNet General Use — better edges</source>
    <translation>ISNet General Use — better edges</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="179"/>
    <source>ISNet generation (~178 MB), typically with cleaner edges and less residue than U²-Net.</source>
    <translation>ISNet generation (~178 MB), typically with cleaner edges and less residue than U²-Net.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="181"/>
    <source>Cleaner edges, general use</source>
    <translation>Cleaner edges, general use</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="183"/>
    <source>ISNet Anime — illustration</source>
    <translation>ISNet Anime — illustration</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="184"/>
    <source>Optimized for anime/illustration (~176 MB): keeps lines and flat areas intact.</source>
    <translation>Optimized for anime/illustration (~176 MB): keeps lines and flat areas intact.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="186"/>
    <source>Anime and illustrations</source>
    <translation>Anime and illustrations</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="188"/>
    <source>BRIA RMBG-1.4 — high definition</source>
    <translation>BRIA RMBG-1.4 — high definition</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="189"/>
    <source>Modern model from BRIA AI (~176 MB): excellent precision in hair, pets and fine studio cutouts.</source>
    <translation>Modern model from BRIA AI (~176 MB): excellent precision in hair, pets and fine studio cutouts.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="193"/>
    <source>Hair, pets, studio cutouts</source>
    <translation>Hair, pets, studio cutouts</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="195"/>
    <source>BRIA RMBG-2.0 — maximum precision</source>
    <translation>BRIA RMBG-2.0 — maximum precision</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="196"/>
    <source>Latest version from BRIA AI (~977 MB): professional-grade segmentation with highest accuracy on complex details.</source>
    <translation>Latest version from BRIA AI (~977 MB): professional-grade segmentation with highest accuracy on complex details.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="200"/>
    <source>Highest precision (very large)</source>
    <translation>Highest precision (very large)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="202"/>
    <source>BiRefNet — state of the art</source>
    <translation>BiRefNet — state of the art</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="203"/>
    <source>Bilateral Reference Network (~928 MB): maximum fidelity and microscopic detail on edges.</source>
    <translation>Bilateral Reference Network (~928 MB): maximum fidelity and microscopic detail on edges.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="207"/>
    <source>Maximum edge fidelity (very large)</source>
    <translation>Maximum edge fidelity (very large)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="237"/>
    <source>Recommended</source>
    <translation>Recommended</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="252"/>
    <source>Verifying…</source>
    <translation>Verifying…</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="258"/>
    <source>Size: %1 of %2</source>
    <translation>Size: %1 of %2</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="262"/>
    <source>Unexpected size: %1 (expected %2)</source>
    <translation>Unexpected size: %1 (expected %2)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="267"/>
    <source>Verifying integrity (SHA256)…</source>
    <translation>Verifying integrity (SHA256)…</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="371"/>
    <source>Verified ✓</source>
    <translation>Verified ✓</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="377"/>
    <source>Installed.</source>
    <translation>Installed.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="378"/>
    <source>Integrity verified (SHA256).</source>
    <translation>Integrity verified (SHA256).</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="381"/>
    <source>Incomplete file: %1 of %2.</source>
    <translation>Incomplete file: %1 of %2.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="386"/>
    <source>Corrupt file: SHA256 or size does not match the expected value. Download it again.</source>
    <translation>Corrupt file: SHA256 or size does not match the expected value. Download it again.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="389"/>
    <source>Model not installed.</source>
    <translation>Model not installed.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="437"/>
    <source>Error: not enough free disk space (%1 needed, %2 available).</source>
    <translation>Error: not enough free disk space (%1 needed, %2 available).</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="458"/>
    <source>Error: could not write to </source>
    <translation>Error: could not write to </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="505"/>
    <source>Resuming download… </source>
    <translation>Resuming download… </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="505"/>
    <source>Downloading </source>
    <translation>Downloading </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="522"/>
    <source>Downloading… %1 / %2 (%3%)</source>
    <translation>Downloading… %1 / %2 (%3%)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="527"/>
    <source>Downloading… </source>
    <translation>Downloading… </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="576"/>
    <source> — disk full or permission denied.</source>
    <translation> — disk full or permission denied.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="622"/>
    <source>Download cancelled.</source>
    <translation>Download cancelled.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="623"/>
    <source>Download error: </source>
    <translation>Download error: </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="631"/>
    <source>Error: SHA256 verification failed (file corrupted or tampered with on the server). Download rejected and deleted.</source>
    <translation>Error: SHA256 verification failed (file corrupted or tampered with on the server). Download rejected and deleted.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="642"/>
    <source>Error: unexpected size (%1 bytes, expected %2). Download rejected and deleted.</source>
    <translation>Error: unexpected size (%1 bytes, expected %2). Download rejected and deleted.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="656"/>
    <source>Error: could not replace the existing model.</source>
    <translation>Error: could not replace the existing model.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="663"/>
    <source>Model installed: </source>
    <translation>Model installed: </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="671"/>
    <source>Error: could not finalize </source>
    <translation>Error: could not finalize </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="687"/>
    <source>Delete model</source>
    <translation>Delete model</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="688"/>
    <source>Delete "%1" from disk? This cannot be undone.</source>
    <translation>Delete "%1" from disk? This cannot be undone.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="712"/>
    <source>Removed: </source>
    <translation>Removed: </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="716"/>
    <source>Could not remove: </source>
    <translation>Could not remove: </translation>
  </message>
</context>
<context>
  <name>src/gui/batchtabcontroller.cpp</name>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="52"/>
    <source>Batch Processing</source>
    <translation>Batch Processing</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="54"/>
    <source>Process entire folders of images without freezing your computer. Cutout images are saved automatically.</source>
    <translation>Process entire folders of images without freezing your computer. Cutout images are saved automatically.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="73"/>
    <source>Select or drop a folder with images...</source>
    <translation>Select or drop a folder with images...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="75"/>
    <source>Choose folder...</source>
    <translation>Choose folder...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="78"/>
    <source>Source folder:</source>
    <translation>Source folder:</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="87"/>
    <source>Save to...</source>
    <translation>Save to...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="90"/>
    <source>Destination folder:</source>
    <translation>Destination folder:</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="101"/>
    <source>Ready</source>
    <translation>Ready</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="104"/>
    <source>No source folder selected.</source>
    <translation>No source folder selected.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="106"/>
    <source>Batch ready summary</source>
    <translation>Batch ready summary</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="119"/>
    <source>Process batch</source>
    <translation>Process batch</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="126"/>
    <source>Open output folder</source>
    <translation>Open output folder</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="143"/>
    <source>No batch processed yet.</source>
    <translation>No batch processed yet.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="145"/>
    <source>Batch summary</source>
    <translation>Batch summary</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="153"/>
    <source>Show processing log ▾</source>
    <translation>Show processing log ▾</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="157"/>
    <source>Show processing log</source>
    <translation>Show processing log</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="173"/>
    <source>Hide processing log ▴</source>
    <translation>Hide processing log ▴</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="210"/>
    <source>The source folder does not exist.</source>
    <translation>The source folder does not exist.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="228"/>
    <source>Color key</source>
    <translation>Color key</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="234"/>
    <source>AI · %1</source>
    <translation>AI · %1</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="237"/>
    <source>%1 image(s) ready · output: %2 · format: %3 · %4</source>
    <translation>%1 image(s) ready · output: %2 · format: %3 · %4</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="260"/>
    <source>%1/%2 done · %3 OK · %4 failed</source>
    <translation>%1/%2 done · %3 OK · %4 failed</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="308"/>
    <source>Choose image folder</source>
    <translation>Choose image folder</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="316"/>
    <source>Choose destination folder</source>
    <translation>Choose destination folder</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="328"/>
    <source>Cancellation requested; finishing the current image...</source>
    <translation>Cancellation requested; finishing the current image...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="334"/>
    <source>Warning</source>
    <translation>Warning</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="335"/>
    <source>Select a folder first.</source>
    <translation>Select a folder first.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="353"/>
    <source>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package).</source>
    <translation>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package).</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="367"/>
    <source>Error</source>
    <translation>Error</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="368"/>
    <source>Could not create the output directory:
</source>
    <translation>Could not create the output directory:
</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="377"/>
    <source>No images found in the folder.</source>
    <translation>No images found in the folder.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="397"/>
    <source>The model file could not be found:
</source>
    <translation>The model file could not be found:
</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="422"/>
    <source>Cancel batch</source>
    <translation>Cancel batch</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="431"/>
    <source>Processing %1 file(s)</source>
    <translation>Processing %1 file(s)</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="459"/>
    <source>ONNX error: </source>
    <translation>ONNX error: </translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="460"/>
    <source>Unknown error processing the image</source>
    <translation>Unknown error processing the image</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="538"/>
    <source>Cancelled</source>
    <translation>Cancelled</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="539"/>
    <source>Completed</source>
    <translation>Completed</translation>
  </message>
</context>
<context>
  <name>src/gui/emptystatecard.cpp</name>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="37"/>
    <source>Drag and drop an image here</source>
    <translation>Drag and drop an image here</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="45"/>
    <source>PNG, JPG, WebP, BMP or TIFF • 100% local and private</source>
    <translation>PNG, JPG, WebP, BMP or TIFF • 100% local and private</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="57"/>
    <source>Open image (Ctrl+O)</source>
    <translation>Open image (Ctrl+O)</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="63"/>
    <source>Paste (Ctrl+V)</source>
    <translation>Paste (Ctrl+V)</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="68"/>
    <source>Manage models</source>
    <translation>Manage models</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="72"/>
    <source>Download or verify an ONNX model</source>
    <translation>Download or verify an ONNX model</translation>
  </message>
</context>
<context>
  <name>src/gui/helpwidget.cpp</name>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="208"/>
    <source>100% local</source>
    <translation>100% local</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="219"/>
    <source>Local background editor</source>
    <translation>Local background editor</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="226"/>
    <source>100% Local and Private — your images are processed on your computer and never uploaded. Ideal for personal photos, documents and sprites.</source>
    <translation>100% Local and Private — your images are processed on your computer and never uploaded. Ideal for personal photos, documents and sprites.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="232"/>
    <source>Quick start</source>
    <translation>Quick start</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="233"/>
    <source>Removal modes</source>
    <translation>Removal modes</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="234"/>
    <source>Refine &amp; export</source>
    <translation>Refine &amp; export</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="235"/>
    <source>Batch &amp; models</source>
    <translation>Batch &amp; models</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="236"/>
    <source>Shortcuts</source>
    <translation>Shortcuts</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="237"/>
    <source>Formats</source>
    <translation>Formats</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="238"/>
    <source>FAQ</source>
    <translation>FAQ</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="243"/>
    <source>On this page:</source>
    <translation>On this page:</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="275"/>
    <source>Quick 4-Step Workflow</source>
    <translation>Quick 4-Step Workflow</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="278"/>
    <source>Open or Paste</source>
    <translation>Open or Paste</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="279"/>
    <source>Drag an image, press &lt;b&gt;Ctrl+O&lt;/b&gt; or paste with &lt;b&gt;Ctrl+V&lt;/b&gt;.</source>
    <translation>Drag an image, press &lt;b&gt;Ctrl+O&lt;/b&gt; or paste with &lt;b&gt;Ctrl+V&lt;/b&gt;.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="280"/>
    <source>Choose the Mode</source>
    <translation>Choose the Mode</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="281"/>
    <source>&lt;b&gt;AI&lt;/b&gt; for photos; &lt;b&gt;Color (Chroma Key)&lt;/b&gt; for Pixel Art. Press &lt;b&gt;Ctrl+D&lt;/b&gt; to run.</source>
    <translation>&lt;b&gt;AI&lt;/b&gt; for photos; &lt;b&gt;Color (Chroma Key)&lt;/b&gt; for Pixel Art. Press &lt;b&gt;Ctrl+D&lt;/b&gt; to run.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="282"/>
    <source>Touch Up &amp; Effects</source>
    <translation>Touch Up &amp; Effects</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="283"/>
    <source>Brush (Restore/Erase), Auto-Crop, Sticker, Shadow. &lt;b&gt;Ctrl+Z&lt;/b&gt; undoes.</source>
    <translation>Brush (Restore/Erase), Auto-Crop, Sticker, Shadow. &lt;b&gt;Ctrl+Z&lt;/b&gt; undoes.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="284"/>
    <source>Save or Drag-Out</source>
    <translation>Save or Drag-Out</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="285"/>
    <source>&lt;b&gt;Ctrl+S&lt;/b&gt; saves, &lt;b&gt;Ctrl+C&lt;/b&gt; copies, or drag the result to another app.</source>
    <translation>&lt;b&gt;Ctrl+S&lt;/b&gt; saves, &lt;b&gt;Ctrl+C&lt;/b&gt; copies, or drag the result to another app.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="303"/>
    <source>Which Removal Mode to Choose?</source>
    <translation>Which Removal Mode to Choose?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="315"/>
    <source>AI Mode (Neural Network)</source>
    <translation>AI Mode (Neural Network)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="316"/>
    <source>For real photos, products, people and pets. Analyzes complex shapes and hair. Extra models (BRIA RMBG, BiRefNet, ISNet) in the &lt;b&gt;Models&lt;/b&gt; tab. GPU via CUDA/DirectML when available.</source>
    <translation>For real photos, products, people and pets. Analyzes complex shapes and hair. Extra models (BRIA RMBG, BiRefNet, ISNet) in the &lt;b&gt;Models&lt;/b&gt; tab. GPU via CUDA/DirectML when available.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="318"/>
    <source>Color Mode / Chroma Key (Pixel Art)</source>
    <translation>Color Mode / Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="319"/>
    <source>For &lt;b&gt;Pixel Art&lt;/b&gt;, sprites (magenta #FF00FF background), flat-color logos. Auto-detects corner color (&lt;b&gt;Detect background&lt;/b&gt;), 100% crisp edges, instant execution.</source>
    <translation>For &lt;b&gt;Pixel Art&lt;/b&gt;, sprites (magenta #FF00FF background), flat-color logos. Auto-detects corner color (&lt;b&gt;Detect background&lt;/b&gt;), 100% crisp edges, instant execution.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="333"/>
    <source>Tools &amp; Features</source>
    <translation>Tools &amp; Features</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="344"/>
    <source>Auto-Crop</source>
    <translation>Auto-Crop</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="345"/>
    <source>Crops empty transparent margins around the subject.</source>
    <translation>Crops empty transparent margins around the subject.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="346"/>
    <source>Drag Result</source>
    <translation>Drag Result</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="347"/>
    <source>Drag the PNG straight into Photoshop, Discord or folders.</source>
    <translation>Drag the PNG straight into Photoshop, Discord or folders.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="348"/>
    <source>Compare Mode</source>
    <translation>Compare Mode</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="349"/>
    <source>Interactive before/after slider in real time.</source>
    <translation>Interactive before/after slider in real time.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="350"/>
    <source>Sticker / Shadow</source>
    <translation>Sticker / Shadow</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="351"/>
    <source>Adjustable sticker outline and drop shadow.</source>
    <translation>Adjustable sticker outline and drop shadow.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="352"/>
    <source>Light/Dark Theme</source>
    <translation>Light/Dark Theme</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="353"/>
    <source>Toggle in the header; preference is saved.</source>
    <translation>Toggle in the header; preference is saved.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="354"/>
    <source>View Mask</source>
    <translation>View Mask</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="355"/>
    <source>&lt;b&gt;Ctrl+M&lt;/b&gt; shows only the alpha mask channel.</source>
    <translation>&lt;b&gt;Ctrl+M&lt;/b&gt; shows only the alpha mask channel.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="378"/>
    <source>Keyboard Shortcuts (complete)</source>
    <translation>Keyboard Shortcuts (complete)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="381"/>
    <source>open image</source>
    <translation>open image</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="382"/>
    <source>paste from clipboard</source>
    <translation>paste from clipboard</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="383"/>
    <source>remove background (AI or Color)</source>
    <translation>remove background (AI or Color)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="384"/>
    <source>save result</source>
    <translation>save result</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="385"/>
    <source>copy result</source>
    <translation>copy result</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="386"/>
    <source>copy (alternate)</source>
    <translation>copy (alternate)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="387"/>
    <source>undo brush / removal</source>
    <translation>undo brush / removal</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="388"/>
    <source>redo</source>
    <translation>redo</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="389"/>
    <source>redo (alternate)</source>
    <translation>redo (alternate)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="390"/>
    <source>toggle alpha mask view</source>
    <translation>toggle alpha mask view</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="391"/>
    <source>zoom at cursor</source>
    <translation>zoom at cursor</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="392"/>
    <source>zoom in / out</source>
    <translation>zoom in / out</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="393"/>
    <source>zoom in</source>
    <translation>zoom in</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="394"/>
    <source>zoom actual pixels (1:1)</source>
    <translation>zoom actual pixels (1:1)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="395"/>
    <source>fit to workspace</source>
    <translation>fit to workspace</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="396"/>
    <source>brush smaller / larger</source>
    <translation>brush smaller / larger</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="397"/>
    <source>open this Help tab</source>
    <translation>open this Help tab</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="398"/>
    <source>quit</source>
    <translation>quit</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="412"/>
    <source>Image Formats</source>
    <translation>Image Formats</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="427"/>
    <source>Input</source>
    <translation>Input</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="429"/>
    <source>Output</source>
    <translation>Output</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="431"/>
    <source>Extra (with plugin)</source>
    <translation>Extra (with plugin)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="446"/>
    <source>Extra formats require the &lt;code&gt;qt6-image-formats-plugins&lt;/code&gt; package (Linux: &lt;code&gt;sudo apt install qt6-image-formats-plugins&lt;/code&gt;).</source>
    <translation>Extra formats require the &lt;code&gt;qt6-image-formats-plugins&lt;/code&gt; package (Linux: &lt;code&gt;sudo apt install qt6-image-formats-plugins&lt;/code&gt;).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="452"/>
    <source>Batch Processing &amp; CLI</source>
    <translation>Batch Processing &amp; CLI</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="472"/>
    <source>The &lt;b&gt;Batch&lt;/b&gt; tab converts whole folders in the GUI. The CLI provides the same engine for scripts and servers. Ctrl+C stops the batch cleanly (already processed images are kept).</source>
    <translation>The &lt;b&gt;Batch&lt;/b&gt; tab converts whole folders in the GUI. The CLI provides the same engine for scripts and servers. Ctrl+C stops the batch cleanly (already processed images are kept).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="474"/>
    <source>Tip: use -j N to process N images in parallel.</source>
    <translation>Tip: use -j N to process N images in parallel.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="483"/>
    <source>Are the edges blurry?</source>
    <translation>Are the edges blurry?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="484"/>
    <source>Try a high-precision model in the Models tab (BRIA RMBG 2.0 or BiRefNet). For Pixel Art, always use Color/Chroma Key mode with 0% tolerance.</source>
    <translation>Try a high-precision model in the Models tab (BRIA RMBG 2.0 or BiRefNet). For Pixel Art, always use Color/Chroma Key mode with 0% tolerance.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="485"/>
    <source>Can I use a GPU?</source>
    <translation>Can I use a GPU?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="486"/>
    <source>Yes — if ONNX Runtime has CUDA/DirectML, the app uses it automatically. Force with &lt;code&gt;ALETHEIA_PROVIDER=cuda&lt;/code&gt; (or dml/coreml/cpu).</source>
    <translation>Yes — if ONNX Runtime has CUDA/DirectML, the app uses it automatically. Force with &lt;code&gt;ALETHEIA_PROVIDER=cuda&lt;/code&gt; (or dml/coreml/cpu).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="487"/>
    <source>Where are downloaded models stored?</source>
    <translation>Where are downloaded models stored?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="488"/>
    <source>In &lt;code&gt;~/.local/share/aletheia/models&lt;/code&gt; (Linux), &lt;code&gt;%APPDATA%\aletheia\models&lt;/code&gt; (Windows) or Application Support (macOS). Auto-detected by both GUI and CLI.</source>
    <translation>In &lt;code&gt;~/.local/share/aletheia/models&lt;/code&gt; (Linux), &lt;code&gt;%APPDATA%\aletheia\models&lt;/code&gt; (Windows) or Application Support (macOS). Auto-detected by both GUI and CLI.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="489"/>
    <source>How to batch-process a folder?</source>
    <translation>How to batch-process a folder?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="490"/>
    <source>Open the &lt;b&gt;Batch&lt;/b&gt; tab, pick input/output folders, and process. Or use the CLI: &lt;code&gt;aletheia_cli input_folder -o output_folder -j 4&lt;/code&gt;.</source>
    <translation>Open the &lt;b&gt;Batch&lt;/b&gt; tab, pick input/output folders, and process. Or use the CLI: &lt;code&gt;aletheia_cli input_folder -o output_folder -j 4&lt;/code&gt;.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="491"/>
    <source>Transparent background — can't detect color?</source>
    <translation>Transparent background — can't detect color?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="492"/>
    <source>The &lt;b&gt;Detect background&lt;/b&gt; button ignores transparent pixels and finds the dominant opaque color. If the image is 100% transparent, the default is magenta (#FF00FF).</source>
    <translation>The &lt;b&gt;Detect background&lt;/b&gt; button ignores transparent pixels and finds the dominant opaque color. If the image is 100% transparent, the default is magenta (#FF00FF).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="518"/>
    <source>by</source>
    <translation>by</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="520"/>
    <source>GitHub Repository</source>
    <translation>GitHub Repository</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="521"/>
    <source>Report an Issue</source>
    <translation>Report an Issue</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="522"/>
    <source>Releases / What's New</source>
    <translation>Releases / What's New</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="545"/>
    <source>U²-Net / IS-Net / BiRefNet models · ONNX files by </source>
    <translation>U²-Net / IS-Net / BiRefNet models · ONNX files by </translation>
  </message>
</context>
<context>
  <name>src/gui/inferenceworker.cpp</name>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="104"/>
    <source>Failure: </source>
    <translation>Failure: </translation>
  </message>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="105"/>
    <source>Unknown error during inference.</source>
    <translation>Unknown error during inference.</translation>
  </message>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="106"/>
    <source>Inference cancelled by user.</source>
    <translation>Inference cancelled by user.</translation>
  </message>
</context>
<context>
  <name>src/gui/mainwindow.cpp</name>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="187"/>
    <source>No image selected</source>
    <translation>No image selected</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="189"/>
    <source>No image</source>
    <translation>No image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="196"/>
    <source>Open image</source>
    <translation>Open image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="199"/>
    <source>Remove background</source>
    <translation>Remove background</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="200"/>
    <source>Save image</source>
    <translation>Save image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="203"/>
    <source>Browse...</source>
    <translation>Browse...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="204"/>
    <source>Undo</source>
    <translation>Undo</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="205"/>
    <source>Redo</source>
    <translation>Redo</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="207"/>
    <source>Drag result</source>
    <translation>Drag result</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="208"/>
    <source>Revert to original</source>
    <translation>Revert to original</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="214"/>
    <source>Refine edges</source>
    <translation>Refine edges</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="216"/>
    <source>Clean noise</source>
    <translation>Clean noise</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="217"/>
    <source>Sticker outline</source>
    <translation>Sticker outline</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="220"/>
    <source>Drop shadow</source>
    <translation>Drop shadow</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="229"/>
    <source>Detect background</source>
    <translation>Detect background</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="231"/>
    <source>Connected only (Wand)</source>
    <translation>Connected only (Wand)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="232"/>
    <source>Pixel Art mode (sharp edges)</source>
    <translation>Pixel Art mode (sharp edges)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="235"/>
    <source>Remove background color</source>
    <translation>Remove background color</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="241"/>
    <source>Preserve metadata (EXIF)</source>
    <translation>Preserve metadata (EXIF)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="403"/>
    <source>Reverted to original image.</source>
    <translation>Reverted to original image.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="466"/>
    <source>(empty)</source>
    <translation>(empty)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="478"/>
    <source>Clear list</source>
    <translation>Clear list</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="494"/>
    <source>The file no longer exists:
</source>
    <translation>The file no longer exists:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="503"/>
    <source>Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)</source>
    <translation>Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="514"/>
    <source>Could not load:
</source>
    <translation>Could not load:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="519"/>
    <source>

The .%1 format requires the 'qt6-image-formats-plugins' package (HEIC/AVIF/WebP).</source>
    <translation>

The .%1 format requires the 'qt6-image-formats-plugins' package (HEIC/AVIF/WebP).</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="533"/>
    <source>Large image</source>
    <translation>Large image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="534"/>
    <source>This image is %1 MP. Processing may be slow and use a lot of RAM. Consider resizing it first.</source>
    <translation>This image is %1 MP. Processing may be slow and use a lot of RAM. Consider resizing it first.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="565"/>
    <source>Loaded: </source>
    <translation>Loaded: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="571"/>
    <source>Load ONNX model</source>
    <translation>Load ONNX model</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="586"/>
    <source>Model set: </source>
    <translation>Model set: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="597"/>
    <source>Preloading model...</source>
    <translation>Preloading model...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="620"/>
    <source>Choose background color</source>
    <translation>Choose background color</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="632"/>
    <source>Choose background image</source>
    <translation>Choose background image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="651"/>
    <source>Open an image first.</source>
    <translation>Open an image first.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="658"/>
    <source>Cancellation requested.</source>
    <translation>Cancellation requested.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="667"/>
    <source>Batch cancellation requested.</source>
    <translation>Batch cancellation requested.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="679"/>
    <source>Removing background...</source>
    <translation>Removing background...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="708"/>
    <source>Result from a previous image ignored.</source>
    <translation>Result from a previous image ignored.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="722"/>
    <source>Failed to remove the background:
</source>
    <translation>Failed to remove the background:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="742"/>
    <source>Background removed.</source>
    <translation>Background removed.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="764"/>
    <source>Remove the background first.</source>
    <translation>Remove the background first.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="792"/>
    <source>Extension adjusted to the chosen format: </source>
    <translation>Extension adjusted to the chosen format: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="797"/>
    <source>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package). Use PNG instead.</source>
    <translation>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package). Use PNG instead.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="806"/>
    <source>Alpha-less format: white background applied on save.</source>
    <translation>Alpha-less format: white background applied on save.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="821"/>
    <source>Processing image for save...</source>
    <translation>Processing image for save...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="857"/>
    <source>Could not save:
</source>
    <translation>Could not save:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="864"/>
    <source>OK</source>
    <translation>OK</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="865"/>
    <source>Saved:
</source>
    <translation>Saved:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="867"/>
    <source>Image saved: </source>
    <translation>Image saved: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="925"/>
    <source>Failed to prepare image for clipboard.</source>
    <translation>Failed to prepare image for clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="931"/>
    <source>Result copied to the clipboard.</source>
    <translation>Result copied to the clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="950"/>
    <source>Failed to encode PNG for clipboard.</source>
    <translation>Failed to encode PNG for clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="957"/>
    <source>Transparent PNG copied to clipboard.</source>
    <translation>Transparent PNG copied to clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="980"/>
    <source>Could not write the temporary file:
</source>
    <translation>Could not write the temporary file:
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1042"/>
    <source>⬆ &lt;a href="%1" style="color:#102217;"&gt;New version %2 available — click to open releases&lt;/a&gt;</source>
    <translation>⬆ &lt;a href="%1" style="color:#102217;"&gt;New version %2 available — click to open releases&lt;/a&gt;</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1085"/>
    <source>Cancel processing</source>
    <translation>Cancel processing</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1087"/>
    <source>Cancels the current operation</source>
    <translation>Cancels the current operation</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1171"/>
    <source>U²-Netp — fast (~5 MB)</source>
    <translation>U²-Netp — fast (~5 MB)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1173"/>
    <source>U²-Net  — quality (~176 MB)</source>
    <translation>U²-Net  — quality (~176 MB)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1200"/>
    <source>Custom path</source>
    <translation>Custom path</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1223"/>
    <source>Finishing processing before closing...</source>
    <translation>Finishing processing before closing...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1303"/>
    <source>Multiple items dropped; opening the first.</source>
    <translation>Multiple items dropped; opening the first.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1312"/>
    <source>Batch folder: </source>
    <translation>Batch folder: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1345"/>
    <source>Picked color: </source>
    <translation>Picked color: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1449"/>
    <source>Pasted from clipboard</source>
    <translation>Pasted from clipboard</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1457"/>
    <source>Image pasted from clipboard.</source>
    <translation>Image pasted from clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1473"/>
    <source>Clipboard</source>
    <translation>Clipboard</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1474"/>
    <source>No image found in the clipboard.</source>
    <translation>No image found in the clipboard.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1501"/>
    <source>No empty border to crop.</source>
    <translation>No empty border to crop.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1511"/>
    <source>Auto-crop applied</source>
    <translation>Auto-crop applied</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1598"/>
    <source>Target color to remove (%1)</source>
    <translation>Target color to remove (%1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1618"/>
    <source>Sticker outline color (%1)</source>
    <translation>Sticker outline color (%1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1625"/>
    <source>Choose outline color</source>
    <translation>Choose outline color</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1646"/>
    <source>Choose background color to remove</source>
    <translation>Choose background color to remove</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1658"/>
    <source>Corner color detected: </source>
    <translation>Corner color detected: </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1732"/>
    <source>Color removal completed</source>
    <translation>Color removal completed</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1733"/>
    <source>Color</source>
    <translation>Color</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1735"/>
    <source>Tolerance</source>
    <translation>Tolerance</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1738"/>
    <source>Color removal failed.</source>
    <translation>Color removal failed.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1801"/>
    <source>Discard the removal and revert to the original image</source>
    <translation>Discard the removal and revert to the original image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1802"/>
    <source>Revert to original image</source>
    <translation>Revert to original image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1806"/>
    <source>Mirror horizontal</source>
    <translation>Mirror horizontal</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1809"/>
    <source>Mirror vertical</source>
    <translation>Mirror vertical</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1814"/>
    <source>Pick</source>
    <translation>Pick</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1818"/>
    <source>Pick target color from the original image</source>
    <translation>Pick target color from the original image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1820"/>
    <source>Pick target color from image</source>
    <translation>Pick target color from image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1833"/>
    <source>Click the original image to pick the color to remove.</source>
    <translation>Click the original image to pick the color to remove.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1837"/>
    <source>Custom</source>
    <translation>Custom</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1838"/>
    <source>Standard (Transparent)</source>
    <translation>Standard (Transparent)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1839"/>
    <source>E-commerce (White + Shadow)</source>
    <translation>E-commerce (White + Shadow)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1840"/>
    <source>Sticker (White Outline)</source>
    <translation>Sticker (White Outline)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1841"/>
    <source>Portrait (Blurred Background)</source>
    <translation>Portrait (Blurred Background)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1844"/>
    <source>Transparent</source>
    <translation>Transparent</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1846"/>
    <source>White</source>
    <translation>White</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1848"/>
    <source>Black</source>
    <translation>Black</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1849"/>
    <source>Custom...</source>
    <translation>Custom...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1850"/>
    <source>Original blur (Portrait)</source>
    <translation>Original blur (Portrait)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1851"/>
    <source>Background image...</source>
    <translation>Background image...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1855"/>
    <source>Restore</source>
    <translation>Restore</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1856"/>
    <source>Erase</source>
    <translation>Erase</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1867"/>
    <source>Edge refinement intensity</source>
    <translation>Edge refinement intensity</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1874"/>
    <source>Sticker outline color</source>
    <translation>Sticker outline color</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1893"/>
    <source>JPEG and WebP quality</source>
    <translation>JPEG and WebP quality</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1896"/>
    <source>PNG compression level (0 none, 9 maximum)</source>
    <translation>PNG compression level (0 none, 9 maximum)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1898"/>
    <source>Copy EXIF, GPS and text metadata to JPEG and PNG</source>
    <translation>Copy EXIF, GPS and text metadata to JPEG and PNG</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1902"/>
    <source>Original</source>
    <translation>Original</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1906"/>
    <source>0°</source>
    <translation>0°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1907"/>
    <source>90°</source>
    <translation>90°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1908"/>
    <source>180°</source>
    <translation>180°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1909"/>
    <source>270°</source>
    <translation>270°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1915"/>
    <source>Removes background color from semi-transparent edges</source>
    <translation>Removes background color from semi-transparent edges</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1929"/>
    <source>Crops transparent empty space around the object</source>
    <translation>Crops transparent empty space around the object</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1930"/>
    <source>Click and drag to drop the PNG into Photoshop, Telegram or folder</source>
    <translation>Click and drag to drop the PNG into Photoshop, Telegram or folder</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1939"/>
    <source>Processing log...</source>
    <translation>Processing log...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1975"/>
    <source>Processing progress</source>
    <translation>Processing progress</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1977"/>
    <source>Processing...</source>
    <translation>Processing...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1993"/>
    <source>Result (editable mask)</source>
    <translation>Result (editable mask)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1995"/>
    <source>Click to restore or erase areas of the mask.</source>
    <translation>Click to restore or erase areas of the mask.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1999"/>
    <source>Brush mode</source>
    <translation>Brush mode</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2000"/>
    <source>Brush radius</source>
    <translation>Brush radius</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2002"/>
    <source>Undo (Ctrl+Z)</source>
    <translation>Undo (Ctrl+Z)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2004"/>
    <source>Redo (Ctrl+Y)</source>
    <translation>Redo (Ctrl+Y)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2009"/>
    <source>Copy result</source>
    <translation>Copy result</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2011"/>
    <source>Copy transparent PNG</source>
    <translation>Copy transparent PNG</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2013"/>
    <source>Browse model...</source>
    <translation>Browse model...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2015"/>
    <source>Auto-crop</source>
    <translation>Auto-crop</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2020"/>
    <source>Target color to remove</source>
    <translation>Target color to remove</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2024"/>
    <source>Removal method</source>
    <translation>Removal method</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2026"/>
    <source>Color tolerance</source>
    <translation>Color tolerance</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2028"/>
    <source>Background on save</source>
    <translation>Background on save</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2029"/>
    <source>Preset</source>
    <translation>Preset</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2030"/>
    <source>Format</source>
    <translation>Format</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2032"/>
    <source>Choose between AI (neural network) or Color/Chroma Key (Pixel Art)</source>
    <translation>Choose between AI (neural network) or Color/Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2062"/>
    <source>Language</source>
    <translation>Language</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2078"/>
    <source>Language (applies after restarting the app)</source>
    <translation>Language (applies after restarting the app)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2083"/>
    <source>Theme</source>
    <translation>Theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2084"/>
    <source>System theme</source>
    <translation>System theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2085"/>
    <source>Light theme</source>
    <translation>Light theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2086"/>
    <source>Dark theme</source>
    <translation>Dark theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2087"/>
    <source>Midnight theme</source>
    <translation>Midnight theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2088"/>
    <source>Ocean theme</source>
    <translation>Ocean theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2089"/>
    <source>Sand theme</source>
    <translation>Sand theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2090"/>
    <source>High contrast theme</source>
    <translation>High contrast theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2091"/>
    <source>Application color theme</source>
    <translation>Application color theme</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2096"/>
    <source>Execution provider</source>
    <translation>Execution provider</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2097"/>
    <source>Provider: Auto</source>
    <translation>Provider: Auto</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2098"/>
    <source>Provider: CPU</source>
    <translation>Provider: CPU</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2099"/>
    <source>Provider: CUDA</source>
    <translation>Provider: CUDA</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2100"/>
    <source>Provider: DirectML</source>
    <translation>Provider: DirectML</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2101"/>
    <source>Provider: CoreML</source>
    <translation>Provider: CoreML</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2102"/>
    <source>Select the ONNX provider. The change applies to the next model load.</source>
    <translation>Select the ONNX provider. The change applies to the next model load.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2109"/>
    <source>Preferences</source>
    <translation>Preferences</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2112"/>
    <source>Appearance, language and AI runtime</source>
    <translation>Appearance, language and AI runtime</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2125"/>
    <source>The language will be applied after restarting Aletheia.</source>
    <translation>The language will be applied after restarting Aletheia.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2152"/>
    <source>Result</source>
    <translation>Result</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2191"/>
    <source>Compare</source>
    <translation>Compare</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2194"/>
    <source>Compare before and after</source>
    <translation>Compare before and after</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2197"/>
    <source>Drag the divider to see before/after (disables the brush)</source>
    <translation>Drag the divider to see before/after (disables the brush)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2203"/>
    <source>Before/after comparison enabled.</source>
    <translation>Before/after comparison enabled.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2204"/>
    <source>Comparison disabled.</source>
    <translation>Comparison disabled.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2207"/>
    <source>Inspector</source>
    <translation>Inspector</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2211"/>
    <source>Show / hide inspector panel</source>
    <translation>Show / hide inspector panel</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2212"/>
    <source>Toggle inspector panel</source>
    <translation>Toggle inspector panel</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2217"/>
    <source>Zoom out</source>
    <translation>Zoom out</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2218"/>
    <source>Zoom out result (Ctrl + mouse wheel)</source>
    <translation>Zoom out result (Ctrl + mouse wheel)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2221"/>
    <source>Zoom in</source>
    <translation>Zoom in</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2222"/>
    <source>Zoom in result (Ctrl + mouse wheel)</source>
    <translation>Zoom in result (Ctrl + mouse wheel)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2224"/>
    <source>Fit</source>
    <translation>Fit</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2227"/>
    <source>Fit result to the workspace (Ctrl+0)</source>
    <translation>Fit result to the workspace (Ctrl+0)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2228"/>
    <source>1:1</source>
    <translation>1:1</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2230"/>
    <source>Zoom actual pixels (Ctrl+1)</source>
    <translation>Zoom actual pixels (Ctrl+1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2231"/>
    <source>Zoom actual pixels (1:1)</source>
    <translation>Zoom actual pixels (1:1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2238"/>
    <source>View</source>
    <translation>View</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2241"/>
    <source>Rendering and pixel grid options</source>
    <translation>Rendering and pixel grid options</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2243"/>
    <source>Pixelated</source>
    <translation>Pixelated</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2247"/>
    <source>Pixelated (no smoothing) vs smooth scaling</source>
    <translation>Pixelated (no smoothing) vs smooth scaling</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2248"/>
    <source>Grid</source>
    <translation>Grid</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2251"/>
    <source>Pixel grid at high zoom</source>
    <translation>Pixel grid at high zoom</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2267"/>
    <source>Latest status message</source>
    <translation>Latest status message</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2276"/>
    <source>Copy result to clipboard (Ctrl+C or Ctrl+Shift+C)</source>
    <translation>Copy result to clipboard (Ctrl+C or Ctrl+Shift+C)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2277"/>
    <source>Copy</source>
    <translation>Copy</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2281"/>
    <source>Copy transparent PNG to clipboard</source>
    <translation>Copy transparent PNG to clipboard</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2284"/>
    <source>Copy PNG</source>
    <translation>Copy PNG</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2388"/>
    <source>Editor</source>
    <translation>Editor</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2432"/>
    <source>Batch finished with errors</source>
    <translation>Batch finished with errors</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2433"/>
    <source>Processed: %1 OK, %2 failed.
See the log for details.</source>
    <translation>Processed: %1 OK, %2 failed.
See the log for details.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2437"/>
    <source>Batch completed</source>
    <translation>Batch completed</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2438"/>
    <source>%1 images processed successfully.</source>
    <translation>%1 images processed successfully.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2451"/>
    <source>Batch</source>
    <translation>Batch</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2453"/>
    <source>Models</source>
    <translation>Models</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2454"/>
    <source>Help</source>
    <translation>Help</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2481"/>
    <source>Execution provider changed; model will reload.</source>
    <translation>Execution provider changed; model will reload.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2694"/>
    <source>Show alpha mask</source>
    <translation>Show alpha mask</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2697"/>
    <source>Toggle alpha mask visualization (alpha-only)</source>
    <translation>Toggle alpha mask visualization (alpha-only)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2703"/>
    <source>File</source>
    <translation>File</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2704"/>
    <source>Open...</source>
    <translation>Open...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2707"/>
    <source>Open recent</source>
    <translation>Open recent</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2709"/>
    <source>Quit</source>
    <translation>Quit</translation>
  </message>
</context>
<context>
  <name>src/gui/maskeditcanvas.cpp</name>
  <message>
    <location filename="src/gui/maskeditcanvas.cpp" line="396"/>
    <source>Click 'Remove background' to generate
a mask and edit it manually</source>
    <translation>Click 'Remove background' to generate
a mask and edit it manually</translation>
  </message>
</context>
<context>
  <name>src/gui/optionspanel.cpp</name>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="83"/>
    <source>1 · Remove</source>
    <translation>1 · Remove</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="91"/>
    <source>AI (Neural network)</source>
    <translation>AI (Neural network)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="94"/>
    <source>Color / Chroma Key (Pixel Art)</source>
    <translation>Color / Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="114"/>
    <source>Custom model file</source>
    <translation>Custom model file</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="153"/>
    <source>Click to choose the color to be removed</source>
    <translation>Click to choose the color to be removed</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="154"/>
    <source>Detects the dominant color in image corners</source>
    <translation>Detects the dominant color in image corners</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="158"/>
    <source>Target color</source>
    <translation>Target color</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="167"/>
    <source>0% for exact pixel art; increase for noisy backgrounds</source>
    <translation>0% for exact pixel art; increase for noisy backgrounds</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="169"/>
    <source>Despill</source>
    <translation>Despill</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="171"/>
    <source>Feather</source>
    <translation>Feather</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="175"/>
    <source>Unchecked: removes color in entire image (including holes between limbs);
Checked: removes only background connected to the borders.</source>
    <translation>Unchecked: removes color in entire image (including holes between limbs);
Checked: removes only background connected to the borders.</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="179"/>
    <source>Keeps edges perfectly sharp without feathering (essential for Pixel Art &amp; Sprites).</source>
    <translation>Keeps edges perfectly sharp without feathering (essential for Pixel Art &amp; Sprites).</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="194"/>
    <source>2 · Refine</source>
    <translation>2 · Refine</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="201"/>
    <source>Brush</source>
    <translation>Brush</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="213"/>
    <source>After removing the background, use the brush to touch up details, auto-crop or drag the result.</source>
    <translation>After removing the background, use the brush to touch up details, auto-crop or drag the result.</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="247"/>
    <source>Intensity</source>
    <translation>Intensity</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="250"/>
    <source>Refinement intensity</source>
    <translation>Refinement intensity</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="262"/>
    <source>Alpha below this value becomes fully transparent</source>
    <translation>Alpha below this value becomes fully transparent</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="263"/>
    <source>Threshold</source>
    <translation>Threshold</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="266"/>
    <source>Noise threshold</source>
    <translation>Noise threshold</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="274"/>
    <source>Width</source>
    <translation>Width</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="277"/>
    <source>Outline width</source>
    <translation>Outline width</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="292"/>
    <source>Blur</source>
    <translation>Blur</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="295"/>
    <source>Shadow blur</source>
    <translation>Shadow blur</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="298"/>
    <source>Offset</source>
    <translation>Offset</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="300"/>
    <source>×</source>
    <translation>×</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="304"/>
    <source>Opacity</source>
    <translation>Opacity</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="307"/>
    <source>Shadow opacity</source>
    <translation>Shadow opacity</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="320"/>
    <source>3 · Export</source>
    <translation>3 · Export</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="332"/>
    <source>PNG (transparent)</source>
    <translation>PNG (transparent)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="333"/>
    <source>JPEG</source>
    <translation>JPEG</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="334"/>
    <source>WebP</source>
    <translation>WebP</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="337"/>
    <source>JPEG/WebP quality</source>
    <translation>JPEG/WebP quality</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="339"/>
    <source>PNG compression</source>
    <translation>PNG compression</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="348"/>
    <source>Final size</source>
    <translation>Final size</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="349"/>
    <source>Rotation</source>
    <translation>Rotation</translation>
  </message>
</context>
<context>
  <name>src/gui/preferencesdialog.cpp</name>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="67"/>
    <source>Appearance</source>
    <translation>Appearance</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="70"/>
    <source>Applied immediately and saved for future sessions.</source>
    <translation>Applied immediately and saved for future sessions.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="80"/>
    <source>Applied after restarting Aletheia.</source>
    <translation>Applied after restarting Aletheia.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="81"/>
    <source>Language and region</source>
    <translation>Language and region</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="90"/>
    <source>Used the next time the AI model is loaded.</source>
    <translation>Used the next time the AI model is loaded.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="91"/>
    <source>AI runtime</source>
    <translation>AI runtime</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="95"/>
    <source>Close</source>
    <translation>Close</translation>
  </message>
</context>
</TS>
