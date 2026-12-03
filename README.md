# MP3 Tag Reader and Editor in C

## 📌 Project Overview

The MP3 Tag Reader and Editor is a C-based application designed to read, display, and modify metadata stored in MP3 audio files using the ID3v2 tagging format.

MP3 files contain metadata information such as song title, artist name, album name, release year, genre, and comments. This project provides an interface to view existing metadata and edit selected tag information without modifying the actual audio content.

The application uses binary file handling techniques to extract and update ID3v2 frames. It also uses temporary file operations to preserve the original audio data while modifying the selected metadata.

## 🎯 Project Objectives

- To understand the structure of ID3v2 metadata.
- To read and display MP3 tag information.
- To modify selected metadata fields.
- To perform binary file operations using C.
- To understand file positioning and frame manipulation.
- To preserve the original audio content during metadata modification.

## ⚙️ Features

- **View Mode:** Displays existing MP3 metadata.
- **Edit Mode:** Allows users to modify selected metadata fields.
- **Tag Selection:** Supports editing individual tags.
- **Frame Identification:** Identifies metadata using ID3v2 frame identifiers.
- **File Validation:** Validates command-line arguments and MP3 file format.
- **Temporary File Handling:** Updates metadata while preserving the original audio data.

## 🏷️ ID3v2 Tag Structure

ID3v2 is a metadata format used to store information about audio files.

The ID3v2 tag consists of a header followed by multiple metadata frames.

### ID3v2 Header

The header contains:
- Identifier (3 bytes): `ID3`
- Version information (2 bytes)
- Flags (1 byte)
- Tag size (4 bytes)

### Metadata Frames

Each frame contains:
- Frame ID (4 bytes)
- Frame Size (4 bytes)
- Frame Flags (2 bytes)
- Text Encoding (1 byte)
- Actual Metadata Content

Common frame identifiers:

| Frame ID | Description |
|---|---|
| TIT2 | Song Title |
| TPE1 | Artist Name |
| TALB | Album Name |
| TYER / TDRC | Release Year |
| TCON | Genre |
| COMM | Comments |

## 📖 Working Principle

### 1. View Operation

The view operation extracts and displays metadata from an MP3 file.

Steps involved:

1. Validate the command-line arguments.
2. Open the MP3 file in binary read mode.
3. Read the 10-byte ID3v2 header.
4. Verify the ID3 identifier.
5. Read the frame information.
6. Extract the frame ID, size, flags, and encoding.
7. Convert frame sizes into the appropriate byte order.
8. Read and display the corresponding metadata.

### 2. Edit Operation

The edit operation modifies the selected metadata field.

Steps involved:

1. Validate the command-line arguments.
2. Identify the metadata field selected by the user.
3. Open the original MP3 file.
4. Read the existing ID3v2 header and frames.
5. Locate the required frame using its frame ID.
6. Update the frame size based on the new metadata.
7. Write the modified tag information into a temporary MP3 file.
8. Copy the remaining original MP3 audio data.
9. Preserve the original audio content while updating the metadata.

## 🛠️ Technologies Used

- C Programming
- File Handling
- Binary File Operations
- Pointers
- Structures
- String Manipulation
- Command-Line Arguments
- File Positioning (`fseek`, `ftell`, `fread`, `fwrite`)
- ID3v2 Metadata Format
- Dynamic Memory Allocation

## 💻 Compilation

Compile the project using GCC:

```bash
gcc *.c -o mp3_tag_reader
```

## ▶️ Execution

### View Mode

```bash
./mp3_tag_reader -v song.mp3
```

### Edit Mode

```bash
./mp3_tag_reader -e -t "New Song Title" song.mp3
```

Other supported edit options:

| Option | Metadata |
|---|---|
| -t | Song Title |
| -a | Artist |
| -A | Album |
| -y | Year |
| -m | Genre |
| -c | Comment |

*Refer to the actual command-line syntax implemented in your source code.*

## 📚 Key Concepts Learned

- Understanding the ID3v2 metadata structure.
- Reading and modifying binary file contents.
- Extracting information using file positioning functions.
- Handling frame sizes and byte-order conversion.
- Working with structures and pointers.
- Managing temporary files during metadata modification.
- Preserving original audio data while editing metadata.

## 🚧 Challenges Faced

- Understanding the ID3v2 header and frame structure.
- Extracting metadata from multiple frames.
- Handling frame sizes and byte-order conversion.
- Updating metadata without corrupting the original MP3 file.
- Managing file pointers and positioning during binary file operations.
- Preserving audio data while modifying tag information.

## 👨‍💻 Author

**Hari Hara Ganesh A**

B.E. Electrical and Electronics Engineering

GitHub: https://github.com/hari-aspirant# MP3-Tag-Reader-and-Editor-in-C
