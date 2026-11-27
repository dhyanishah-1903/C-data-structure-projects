import sys
import subprocess
import os

if len(sys.argv) < 2:
    print("No search query provided.")
    sys.exit(1)

query = sys.argv[1]
print(f"🔍 Searching online for: {query}")

try:
    if os.path.exists("downloaded.mp3"):
        os.remove("downloaded.mp3")

    subprocess.run([
        sys.executable, "-m", "yt_dlp", 
        f"ytsearch1:{query}", 
        "-x", 
        "--audio-format", "mp3", 
        "--audio-quality", "0",
        "-o", "downloaded.mp3",
        "--no-playlist"
    ], check=True)
    print("✅ Download complete!")
except Exception as e:
    print(f"❌ Error downloading song: {e}")