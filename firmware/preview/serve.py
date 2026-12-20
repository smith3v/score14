"""Serve the C++ framebuffer preview on loopback only."""

from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import subprocess
import tempfile

FIRMWARE = Path(__file__).resolve().parents[1]
CORE = FIRMWARE / "lib" / "Score14Core" / "src"
PREVIEW = Path(__file__).resolve().parent
FRAME_BYTES = 64 * 32 * 3


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass

    def send(self, data, content_type):
        self.send_response(200)
        self.send_header("Content-Type", content_type)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path == "/":
            self.send((PREVIEW / "index.html").read_bytes(), "text/html; charset=utf-8")
        elif self.path == "/frame":
            self.frame(0)
        else:
            self.send_error(404)

    def do_POST(self):
        if self.headers.get("Origin") != f"http://127.0.0.1:{self.server.server_port}":
            self.send_error(403)
            return
        if self.path not in {f"/input/{n}" for n in range(1, 6)}:
            self.send_error(404)
            return
        self.frame(int(self.path[-1]))

    def frame(self, command):
        process = self.server.renderer
        try:
            process.stdin.write(f"{command}\n".encode())
            process.stdin.flush()
            frame = process.stdout.read(FRAME_BYTES)
        except BrokenPipeError:
            frame = b""
        if len(frame) != FRAME_BYTES:
            self.send_error(502, "Renderer stopped")
            return
        self.send(frame, "application/octet-stream")


def main():
    with tempfile.TemporaryDirectory(prefix="score14-preview-") as directory:
        binary = Path(directory) / "preview"
        subprocess.run(
            [
                "clang++", "-std=c++11", "-Wall", "-Wextra", "-pedantic",
                "-I", str(CORE), str(PREVIEW / "main.cpp"),
                *(str(source) for source in sorted(CORE.rglob("*.cpp"))),
                "-o", str(binary),
            ],
            check=True,
        )
        with HTTPServer(("127.0.0.1", 8765), Handler) as server:
            with subprocess.Popen(
                [str(binary)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            ) as renderer:
                server.renderer = renderer
                print("Score14 preview: http://127.0.0.1:8765", flush=True)
                try:
                    server.serve_forever()
                except KeyboardInterrupt:
                    pass
                finally:
                    renderer.stdin.close()


if __name__ == "__main__":
    main()
