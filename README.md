# id

Image Data. A Windows command-line app that shows metadata for image, audio and video files.

I encourage you to use exiftool, not id. It's much better in every possible way. id was a way for me to learn about file formats.

The number of hacks per line of code is staggering. Apple, Microsoft, Leica, Panasonic, Olympus, Canon, Nikon, Ricoh, Fujifilm,
and more conspire to ignore standards and make life difficult.

id can also extract the images embedded in raw, FLAC and MP3 files. These are usually JPG or PNG.

The same source builds a second tool, `imgenai`, which reports whether an image's metadata indicates generative AI use. See [imgenai](#imgenai) below.

## Building

Both tools build with the Microsoft C++ compiler for x64. Run the commands from an x64 Visual Studio Developer Command Prompt (or after running `vcvars64.bat`) in the repository directory. The source is `id.cxx` with `djl_strm.hxx` and `provenance.hxx`. The required Windows libraries are linked with `#pragma comment`.

To build `id.exe`, run `m.bat`, which runs:

```
cl /nologo id.cxx /I.\ /O2i /EHac /Zi /Gy /D_AMD64_ /link /incremental:no /OPT:REF
```

To build `imgenai.exe`, run `mimgenai.bat`, which defines `IMGENAI_ONLY`. The `/Fo`, `/Fd` and `/PDB` options keep its object and symbol files separate from those of `id.exe`:

```
cl /nologo /D IMGENAI_ONLY id.cxx /I.\ /O2i /EHac /Zi /Gy /Fo:imgenai.obj /Fd:imgenai-vc.pdb /Fe:imgenai.exe /link /incremental:no /OPT:REF /PDB:imgenai.pdb
```

The GitHub Actions workflow builds both and uploads them as the `application` artifact.

## Regression tests

The [imgenai test suite](tests/README.md) runs offline with locally generated fixtures and attributed CC BY-SA test images.

```powershell
powershell -NoProfile -File .\tests\test-imgenai.ps1
```


## id usage

```
usage: id [-e:name.jpg] [-f] [filename]
  image data enumeration
       filename       filename of the image to check
       -f             Full information is displayed (all binary data, all field values, etc.)
       -e:<output>    Extract highest-resolution embedded image (if one exists) to the file specified.

  examples:
      id img_0178.cr2
      id -f img_0178.cr2
      id img_0178.cr2 /e:178.jpg
      id track.flac /e:track.png

  notes:
      Still-image formats include: JPG, TIFF, PNG, BMP, GIF, SVG, WebP, HEIF/HEIC, AVIF, JP2/J2K, JXL, and camera RAW
      Some non-image formats are supported: FLAC, WAV, MP3, M4A, MP4, MOV, M4V, WMA, WMV
      Some image formats aren't supported yet: presumably many others
      By default, just the first 256 bytes of binary data is displayed. Use -f for all data
      Embedded images may be JPG, PNG, HIF, or some other format
      Fujifilm RAF headers, CFA metadata, raw dimensions, and embedded JPG metadata are parsed
```

## id samples

### JPG

```
parsing input file C:\Users\david\OneDrive\id\07_ilie.jpg
file size:                        61123
mimetype:                             image/jpeg
id marker:                            JFIF
major version:                        1
minor version:                        1
units:                                dots/inch
x density:                           72
y density:                           72
quantization tables:                 1 (16-bit precision: no)
quantization tables:                 1 (16-bit precision: no)
start of frame:                     192 (0xc0) (baseline DCT process frame marker)
bits per sample:                      8
image height:                       700
image width:                        700
color components:                     3 (YCbCr)
compression:                          YCbCr4:4:4 (1 1)
number of components:                 3
```

### Canon CR3

Most of the Canon makernote is omitted where `...` appears.

```
parsing input file C:\Users\david\OneDrive\id\R5_00707.CR3
file size:                     11565650
XMP metadata:
  Rating                : 0
mimetype:                             image/x-canon-cr3
ImageWidth:                           8192
ImageHeight:                          5464
BitsPerSample:                        8, 8, 8
Compression:                          6 (JPEG (old-style))
Make:                                 Canon
Model:                                Canon EOS R5
Orientation:                          1 (horizontal (normal))
XResolution:                          72 / 1 = 72.000000
YResolution:                          72 / 1 = 72.000000
ResolutionUnit:                       inches (2)
DateTime:                             2020:10:24 16:57:01
Artist:
Copyright:
Canon CR3 Exif IFD:
exif IFDOffset 8, NumTags 39
exif ExposureTime:                  4 / 1 = 4.000000
exif FNumber:                       8 / 1 = 8.000000
exif ExposureProgram                manual
exif ISO                            100
exif Sensitivity Type               recommended exposure index
exif Recommended Exposure Index     100
exif ExifVersion                    0231
exif DateTimeOriginal:              2020:10:24 16:57:01
exif CreateDate:                    2020:10:24 16:57:01
exif Offset Time:                   -08:00
exif Offset Time Original:          -08:00
exif Offset Time Digital:           -08:00
exif ComponentsConfiguration:       Y, Cb, Cr, -
exif ShutterSpeedValue:             -131072 / 65536 = -2.000000
exif ApertureValue:                 393216 / 65536 = 6.000000 == f / 8.000000
exif ExposureCompensation:          0 / 1 = 0.000000
exif MeteringMode:                  multi-segment (5)
exif Flash:                         0 - no flash
exif FocalLength:                   11 / 1 = 11.000000
exif User Comment:
exif SubSecTime:                    83
exif SubSecTimeOriginal:            83
exif SubSecTimeDigitized:           83
exif FlashpixVersion                0x30303130
exif Color Space                    sRGB
exif PixelWidth                     8192
exif PixelHeight                    5464
exif XResolution:                   8192000 / 1419 = 5773.079634
exif YResolution:                   5464000 / 947 = 5769.799366
exif SensorSizeUnit:                2 (inches)
exif Custom Rendered:               normal
exif Exposure Mode:                 manual
exif White Balance:                 auto
exif Scene Capture Type:            standard
exif Owner Name:
exif Body Serial Number:            022021002580
exif Lens min/max FL and Aperture:  11.00, 24.00, 0.00, 0.00
exif Lens Model:                    EF11-24mm f/4L USM
exif Lens Serial Number:            2400000736
exif (Computed) sensor WxH:         36.042600, 24.053800
Canon CR3 Makernotes:
canon makernote IFDOffset 0x8 8, NumTags 56, headerBase 0x950 2384
  CameraSettings:
  MacroMode                      : 2 (raw)
  SelfTimer                      : 0 (raw)
  Quality                        : 7 (raw)
  CanonFlashMode                 : 0 (raw)
  ContinuousDrive                : 0 (raw)
  FocusMode                      : 0 (raw)
  RecordMode                     : 12 (raw)
  ...
  AFInfo2:
  AFAreaMode                     : 6
  NumAFPoints                    : 1053
  ValidAFPoints                  : 1
  CanonImageWidth                : 8192
  CanonImageHeight               : 5464
  AFImageWidth                   : 8192
  AFImageHeight                  : 5464
  AF areas (index, width, height, x, y):
    0: 1536, 769, -462, 1014
  CanonMakernote tag 11 ID 40==0x28, type 1, count 16, offset/value 9846:
  ...
Canon CR3 Exif GPS IFD:
GPS IFDOffset 8, NumTags 1
GPS VersionID:                      2.3.0.0
Embedded image found: offset 314368 length 2128644  embedded image header: 0x6008400dbffd8ff; image is likely jpg
```

### JPG with generative AI metadata

This is the [IPTC example image](https://iptc.org/news/iptc-photo-metadata-standard-2025-1-adds-ai-properties/) made with Bing Image Creator. id prints the IPTC source type and what it means. It also displays unverified C2PA fields. The excerpt below shows the older output format. The hex dump is the IPTC-IIM block in the Photoshop APP13 segment.

```
parsing input file C:\Users\david\OneDrive\imgenai\tests\images\iptc-bing-robot.jpeg
file size:                       148681
mimetype:                             image/jpeg
photoshop irb data:
              0xbe  50 68 6f 74 6f 73 68 6f 70 20 33 2e 30 00 38 42 49 4d 04 04 00 00 00 00 00 b8 1c 02 05 00 1d 47  Photoshop 3.0.8BIM.............G
              0xde  65 6e 41 49 20 52 6f 62 6f 74 20 69 6e 20 67 61 72 64 65 6e 20 65 78 61 6d 70 6c 65 1c 02 37 00  enAI Robot in garden example..7.
              0xfe  08 32 30 32 35 31 31 32 36 1c 02 50 00 00 1c 02 6e 00 20 42 72 65 6e 64 61 6e 20 51 75 69 6e 6e  .20251126..P....n. Brendan Quinn
             0x11e  2f 42 69 6e 67 20 49 6d 61 67 65 20 43 72 65 61 74 6f 72 1c 02 78 00 53 43 75 74 65 20 72 6f 62  /Bing Image Creator..x.SCute rob
             0x13e  6f 74 20 73 69 74 74 69 6e 67 20 61 74 20 61 20 63 61 73 74 2d 69 72 6f 6e 20 74 61 62 6c 65 20  ot sitting at a cast-iron table
             0x15e  69 6e 20 61 20 67 61 72 64 65 6e 20 64 72 61 77 69 6e 67 20 61 20 70 69 63 74 75 72 65 20 69 6e  in a garden drawing a picture in
             0x17e  20 61 20 6e 6f 74 65 62 6f 6f 6b 1c 02 00 00 02 00 04                                             a notebook.......
XMP metadata:
  DateCreated           : 2025-11-26
  Title                 : GenAI Robot in garden example
  Description           : Cute robot sitting at a cast-iron table in a garden drawing a picture in a notebook
  Credit                : Brendan Quinn/Bing Image Creator
  DigitalSourceType:    http://cv.iptc.org/newscodes/digitalsourcetype/trainedAlgorithmicMedia
  AI-use interpretation: created using generative AI (IPTC label)
JPEG: C2PA/JUMBF data block detected; Content Credentials may be present
  The signature is not validated; assertion text is only searched for generative AI markers
  Note: a manifest indicates provenance data, not by itself that AI was used
id marker:                            JFIF
major version:                        1
minor version:                        1
units:                                none
x density:                            1
y density:                            1
quantization tables:                 1 (16-bit precision: no)
quantization tables:                 1 (16-bit precision: no)
start of frame:                     192 (0xc0) (baseline DCT process frame marker)
bits per sample:                      8
image height:                      1248
image width:                        832
color components:                     3 (YCbCr)
compression:                          YCbCr4:2:0 (2 2)
number of components:                 3
  AI generator metadata: C2PA manifest (signature not verified): digitalSourceType trainedAlgorithmicMedia
  AI generator metadata: C2PA manifest (signature not verified): generator Microsoft Responsible AI
  AI generator metadata: C2PA manifest (signature not verified): generator Image Creator from Designer
ImageDescription:                     Cute robot sitting at a cast-iron table in a garden drawing a picture in a notebook
XResolution:                          72 / 1 = 72.000000
YResolution:                          72 / 1 = 72.000000
ResolutionUnit:                       inches (2)
YCbCrPositioning:                     1
```

### FLAC

id prints Vorbis comments, including multi-line lyrics, and the metadata of the embedded cover image.

```
parsing input file F:\flac\mini trees\always in motion\01 Moments in Between.flac
file size:                     38054700
mimetype:                             audio/flac
Stream Info:
  Minimum block size               4096
  Maximum block size               4096
  Minimum frame size               5335
  Maximum frame size              21950
  Sample rate per sec             48000
  Channel count                       2
  Bits per sample                    24
  Samples                       8190689
  Length in min:sec                2:50
  MD5 signature                       e344c343c1f4823a023f9467db6ca870
Comments:
  Vendor                              reference libFLAC 1.3.2 20170101
  Title                               Moments in Between
  Artist                              Mini Trees
  Year                                2021
  Comment                             Visit https://minitrees.bandcamp.com
  Album                               Always In Motion
  Track                               1
  Album Artist                        Mini Trees
  Lyrics
Color shades of glass
Faded with the tide
Calls me back

Drifting further toward
Nothing I have known before

Brighter in the morning
Feel it start to calm 
You're taking my hand and you're pulling me on
Leave the ground beneath me, light ethereal scene
Can you tell me what more are we waiting for?

How long are all the moments in between it?

Dreaming again
But I know that it's all in my head 
Dreaming again

Running, hopping fence
Carrying the thought
Is it all a myth?

Reaching further forward
Never wanted something more

Brighter in the morning
Feel it start to calm
You're taking my hand and you're pulling me on
Leave the ground beneath me, light ethereal scene
Can you tell me what more are we waiting for?

How long til you're taking me there?
I'm growing wearier here
But I know it's all the moments in between it
Picture:
  Picture type                        3 Cover (front)
  mime type                           image/jpeg
  Description
  Width                             700
  Height                            700
  Bits per pixel                     24
  Indexed colors                      0
  Image size                     114149
Embedded image metadata:
file size:                       114149
mimetype:                             image/jpeg
id marker:                            JFIF
major version:                        1
minor version:                        1
units:                                dots/inch
x density:                           72
y density:                           72
quantization tables:                 1 (16-bit precision: no)
quantization tables:                 1 (16-bit precision: no)
start of frame:                     192 (0xc0) (baseline DCT process frame marker)
bits per sample:                      8
image height:                       700
image width:                        700
color components:                     3 (YCbCr)
compression:                          YCbCr4:4:4 (1 1)
number of components:                 3
Embedded image found: offset 1504 length 114149  embedded image header: 0x464a1000e0ffd8ff; image is likely jpg
```

### WAV

The hex dumps are shortened where `...` appears.

```
parsing input file C:\Users\david\OneDrive\id\tmbg.wav
file size:                     50759408
header.size (file size - 8):   50759400
mimetype:                      audio/x-wav
chunk: JUNK, size 92
        0x14  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  ................................
        ...
chunk: bext, size 602
        0x78  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  ................................
        ...
chunk: fmt , size 40
  type of format:              1 -- PCM
  channels:                    2
  sample rate (samples/sec):   48000
  dataRate (Bytes/sec):        288000
  blockAlign:                  6
  bits per sample:             24
chunk: minf, size 16
       0x30a  38 f0 6b 95 08 d7 d6 01 02 00 00 00 00 00 00 00                                                  8.k.............
chunk: elm1, size 214
       0x322  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  ................................
        ...
chunk: data, size 50490390
  data size:                   50490390
  sample count:                8415065
  seconds:                     175.313854
       0x400  01 00 00 fc ff ff 06 00 00 fd ff ff 02 00 00 f9 ff ff fc ff ff f5 ff ff ff ff ff fa ff ff fe ff  ................................
        ...
chunk: regn, size 92
   0x302701e  01 00 00 00 00 00 00 00 00 00 00 2a d2 a4 42 6e e7 43 80 00 00 00 00 00 00 00 00 00 59 67 80 00  ...........*..Bn.C..........Yg..
        ...
chunk: umid, size 24
   0x3027082  00 00 00 00 00 00 00 2a d2 a4 42 6e e7 43 80 00 00 00 00 00 00 00 00 00                          .......*..Bn.C..........
chunk: DGDA, size 267853
   0x30270a2  04 00 00 00 01 00 41 6e 61 6c 79 73 69 73 53 65 74 73 48 64 72 04 00 ea 15 04 00 02 00 00 00 41  ......AnalysisSetsHdr..........A
        ...
```

## imgenai

`imgenai` reuses id's parsers to assess whether an image's metadata indicates generative AI use. It prints one of three results, followed by the evidence it found:

- **Metadata declares generative AI use.** An explicit declaration is present. The declarations are listed below.
- **Metadata records an AI-capable editor.** A software field names an editor that has generative features. This shows only that the app was used, not that its generative features were.
- **Metadata cannot determine whether generative AI was used.** Nothing conclusive was found.

Metadata is easy to remove or forge, so no result rules out generative AI, and missing metadata proves nothing.

```
usage: imgenai [-s:<outputbase>] [-c:<settings.toml> [-q] [-m:<manifest.c2pa>]] image
  Assess whether image metadata indicates generative AI may have been used.
  -s:<outputbase>  Write a JPEG copy without recognized AI XMP or C2PA segments.
  -c:<settings.toml>  Run c2patool.exe beside imgenai.exe.
  -q                 With -c, omit the raw validation report.
  -m:<manifest.c2pa> With -c, validate an explicitly supplied detached manifest.
```

The exit code is 0 when the assessment completes, 1 for a usage error, and 2 when the image can't be read or the `-c` or `-s` step fails.

### Sample

The [Firefly-edited photo](tests/images/wikimedia/bentley-firefly-1a.jpg) from the test suite records both Lightroom and Photoshop. The C2PA action identifies the generative edit.

```
RESULT: Metadata declares generative AI use.
Classification: Edited using generative AI
Metadata evidence:
  Generative AI declaration: C2PA manifest (signature not verified): generator Adobe Firefly
  Generative AI declaration: C2PA manifest (signature not verified): digitalSourceType compositeWithTrainedAlgorithmicMedia
  CreatorTool           : Adobe Photoshop Lightroom Classic 14.0.1 (Windows)
  History Software Agent: Adobe Photoshop Lightroom Classic 14.0.1 (Windows)
  History Software Agent: Adobe Photoshop 26.1 (Windows)
  C2PA application: Adobe Photoshop 26.1.0
  Software:                             Adobe Photoshop 26.1 (Windows)
  JPEG: C2PA/JUMBF data block detected; Content Credentials may be present
  C2PA instance ID: xmp.iid:39c7836a-4473-e14f-8a11-a72fd9197663
  C2PA action: c2pa.edited
  C2PA software agent: Adobe Firefly
  C2PA source: http://cv.iptc.org/newscodes/digitalsourcetype/compositeWithTrainedAlgorithmicMedia
  C2PA interpretation: Edited using generative AI
Metadata alone cannot rule out generative AI use.
```

The first `RESULT:` line summarizes the evidence. When the metadata specifies how AI was used, additional lines distinguish generation, generative editing and a generative ingredient. A file can have multiple declarations. A camera capture or algorithmic enhancement alone leaves generative use unknown.

Both tools show supported C2PA fields when present, including the application, software agent, action time, model and instance ID. The embedded scan treats the last manifest as active and follows parent and component ingredient links. When the active manifest only re-encodes its parent (its actions are `c2pa.transcoded` or `c2pa.repackaged`, plus any `c2pa.opened`), as Gemini exports do, the nearest parent with other actions classifies the file. `c2pa.opened` alone isn't enough, because signing tools add it for any parent. It reads selected CBOR claims, actions and ingredients, skips unrelated assertions and limits nesting, field length and record count. Unsupported or incomplete stores can leave evidence unread. The scan does not validate assertion hashes, signatures or asset binding. Use `imgenai -c` for validation.

### What counts as a declaration

None of these are signature-checked. XMP properties are matched by namespace, and values wrapped in `rdf:Alt`, `rdf:Bag` or `rdf:Seq` are read.

| Source | Field | Counts when |
|---|---|---|
| XMP | `Iptc4xmpExt:DigitalSourceType` | The value is `trainedAlgorithmicMedia` or `compositeWithTrainedAlgorithmicMedia`. The IPTC newscodes prefix can use `http` or `https` or be omitted, and a trailing slash is allowed. |
| XMP | `Iptc4xmpExt:AISystemUsed`, `AISystemVersionUsed`, `AIPromptInformation`, `AIPromptWriterName` | Any non-empty value. These fields were added in IPTC Photo Metadata 2025.1. |
| XMP | `photoshop:Credit` | The value is `Made with Google AI` or `Edited with Google AI`, as Google Photos writes, or starts with `Apple Photos Generative Edit`, as Apple Photos writes for edits such as Clean Up (`Apple Photos Generative Edit: Clean Up`). |
| XMP | `xmp:CreatorTool`, `stEvt:softwareAgent` (edit history) | The value names a generator, such as Midjourney, Firefly, DALL-E, Stable Diffusion, ComfyUI, NovelAI, Ideogram or Google Gemini. |
| XMP, PNG `AIGC` text | TC260 `AIGC`, the implicit label from China's GB 45438-2025 | The label is 1, meaning AI-generated. Labels 2 and 3 (possibly and suspected AI-generated) appear only in `id` output. |
| C2PA manifest | Actions, linked ingredients and software fields | A source type declares generative use or a software field names a known generator. A name in an unrelated assertion is ignored. |
| PNG text (`tEXt`, `zTXt`, `iTXt`) | Generator keys such as `parameters`, `prompt` and `workflow`, plus `Comment` and `Description` | The value holds generation settings. Recognized writers are Stable Diffusion WebUI and its forks, ComfyUI, InvokeAI, Fooocus and Easy Diffusion. JSON settings like NovelAI's also count when a seed, positive step count, and sampler have valid values. For ComfyUI, `imgenai` traces recognized image inputs from save nodes back to a sampler. It leaves mixed save paths and workflow-only metadata inconclusive. Legacy InvokeAI `Dream` values need recognizable command-line options, and a Midjourney `Description` needs recognizable prompt flags along with the job ID. Compressed chunks are decompressed, and APNG `comf` chunks are read too. |
| EXIF `UserComment`, GIF and JPEG comments | The comment text | The text holds generation settings. UserComment is decoded from ASCII or from UTF-16 in either byte order. |
| EXIF | `Make`, `Model` | ComfyUI writes graph metadata in these fields for WebP and AVIF. `imgenai` reads the full `prompt:{` field to assess the saved image path. |
| EXIF, PNG | `Software`, PNG `Source` | The value names a generator. |

### AI-capable editors

Adobe documents a desktop preference for disabling generative features in [Photoshop 28.1](https://helpx.adobe.com/uk/photoshop/desktop/generative-ai/turn-generative-ai-features-off-or-on.html), [Lightroom 10.1](https://helpx.adobe.com/lightroom/desktop/edit-photos/turn-generative-ai-features-off-or-on.html) and [Lightroom Classic 16.1](https://helpx.adobe.com/lightroom-classic/desktop/process-and-develop-photos/turn-generative-ai-features-on-or-off.html). For these versions and later, both tools report `Preference state: unknown`. The version identifies a capability. No documented export tag was found for the preference, and an image may retain edits made before a setting changed.

A software field that names one of these editors gives the AI-capable editor result: Adobe Photoshop, Lightroom and Camera Raw, Topaz, Luminar Neo, ON1 Photo RAW, Canva, Picsart, PhotoDirector, Affinity, ACDSee Photo Studio, Google Photos and Samsung Photo Assist. The software fields are CreatorTool, the edit history, and EXIF or PNG `Software`. Names are heuristic aliases matched as whole words, so "Canvas" doesn't match Canva.

Adobe editors count only from the version that added a generative feature. An Adobe string with no version that can be read counts as AI-capable.

| Editor | First version | Feature |
|---|---|---|
| Photoshop | 22.0 | Neural Filters (Generative Fill arrived in 24.6) |
| Lightroom Classic | 13.3 | Generative Remove |
| Lightroom | 7.3 | Generative Remove |
| Camera Raw | 16.3 | Generative Remove |

Photoshop CS and CC versions, and Lightroom before Lightroom Classic, are treated as predating generative features. The cutoffs are in `ClassifyEditor` in `id.cxx`.

### Evidence that doesn't change the result

These are listed as evidence, but the result stays "cannot determine":

- A C2PA manifest with no recognized AI fields, such as a camera credential.
- A generic source type such as `algorithmicMedia` or `digitalCapture`.
- An editor version older than its generative features.
- A malformed XMP packet whose text mentions an AI term. If the packet breaks after a declaration, the parsed declaration still counts.
- An HTTP(S) `dcterms:provenance` reference to a remote C2PA manifest. The metadata scan does not fetch it.

### Where metadata is read

XMP is read from JPEG (including Extended XMP), TIFF-based raw files, CR3, PNG (including `Raw profile type xmp` and `APP1` text), WebP, HEIF/AVIF, JPEG 2000 and JPEG XL. C2PA manifests are read from JPEG APP11, PNG `caBX`, WebP `C2PA`, ISO BMFF (HEIF, AVIF, MP4), JPEG 2000 and JPEG XL. A manifest split over several JPEG APP11 segments is reassembled. PNG EXIF is read from the `eXIf` chunk or, when there is none, from `Raw profile type exif` or `APP1` text, as ImageMagick and Google write it. In 8-bit RGBA PNGs up to 16 megapixels, `imgenai` also checks the alpha channel for NovelAI’s gzip-compressed metadata. It validates the payload checksum and reports the metadata without validating a NovelAI signature. In `imgenai`, Extended XMP must be referenced by standard XMP, cover the declared size without overlapping chunks, and match the reference digest.

These aren't read:
- Brotli-compressed C2PA or JPEG XL metadata boxes.
- Settings kept in sidecar files.
- Provider watermarks such as SynthID and hidden alpha metadata outside 8-bit RGBA PNGs.

### JPEG metadata copy

```
imgenai -s:C:\temp\clean D:\photos\source.jpg
```

The output is `C:\temp\clean.jpg`. Use a base path in an existing directory and omit the extension. The command won't overwrite an existing file.

The copy drops these segments:
- Standard XMP APP1 packets that declare generative AI, name a generator in CreatorTool or the edit history, or are malformed and mention an AI term. Other fields in a dropped packet are lost with it.
- Extended XMP segments whose packet declares generative AI or whose standard packet is dropped. When an extension is removed, its referring standard XMP packet is dropped too, so other fields in that packet can be lost.
- Recognized embedded C2PA APP11 packets, including genuine camera credentials.

EXIF and comments are kept. The copy command lists recognized generator evidence retained in EXIF software fields, EXIF UserComment, or JPEG comments. Image scan data is copied without recompression. Files with trailing data are rejected when segments would be removed, since offsets into trailing images could become invalid.

### Verify Content Credentials

Place [c2patool.exe](https://github.com/contentauth/c2patool/releases) beside `imgenai.exe`. Pass a [C2PA settings file](https://opensource.contentauthenticity.org/docs/c2patool/docs/usage/) that contains the trust policy you want.

```
imgenai -c:C:\temp\c2pa.toml D:\photos\source.jpg
```

The command prints a `C2PA RESULT:` summary followed by the validator’s JSON report. Add `-q` with `-c` to omit the JSON. Trusted results distinguish generation, generative edits, linked generative ingredients, and a capture-only claim bound to the current asset. Check the active manifest's validation state, signature trust, asset-binding result, signed actions and ingredients. The `RESULT:` line reports metadata evidence only, independent of the validation report. A trusted camera capture claim with a matching asset binding is evidence about the current file. A capture claim recorded only as an ingredient describes that input, which can coexist with a later generative edit. A missing or untrusted credential leaves the question open. `id.exe` doesn't use the verifier.

For a detached Content Credential, supply the manifest explicitly:

```powershell
.\imgenai.exe '-c:C:\temp\c2pa.toml' '-m:C:\temp\source.c2pa' -q 'D:\photos\source.jpg'
```

The supplied manifest overrides embedded or remote credentials for this check. The validator tests its signature and asset binding against the image you supplied. The image and sidecar are read-only.

### Optional SynthID watermark check

The [PowerShell 7 helper](check-synthid.ps1) checks one PNG, JPEG, WebP or GIF against the [OpenAI Content Provenance API](https://developers.openai.com/api/docs/guides/content-provenance). Set `OPENAI_API_KEY` as described in the [developer quickstart](https://developers.openai.com/api/docs/quickstart). Add `-SendToOpenAI` only when you want to send the selected file’s original bytes to OpenAI.

```powershell
pwsh -NoProfile -File .\check-synthid.ps1 -Image 'D:\photos\source.jpg' -SendToOpenAI
```

Use `-WhatIf` to preview the upload. Files are limited to 50 MiB. A positive result reports a supported OpenAI SynthID watermark. A negative result leaves AI use inconclusive. Regular `id.exe`, local `imgenai.exe` checks and the folder scan do not use this service.
