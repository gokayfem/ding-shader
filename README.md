# DING

[Play the film on GitHub Pages](https://gokayfem.github.io/ding-shader/)

A tiny hermit crab with a brass bell for a home is trying very hard to walk quietly. A wordless, two-minute short with an original stereo score and sound design.

The browser renders every shot in real time. WebAssembly builds the animated 3D scene, and WebGL 2 shades the characters, sand, water and fog. The 48 kHz soundtrack keeps the film on its 24 fps timeline. The only recorded media in this repository is audio.

## Watching

Open the link in a browser with hardware acceleration, WebGL 2 and WebAssembly. Select **Play film** to start with sound. The player can run silently if AAC audio is unavailable.

Auto adapts the render resolution to the device, up to 1080p. The quality menu also lets you choose a fixed resolution. A slower device can skip frames to stay in sync with the sound. For the best view on a phone, turn it sideways.

| Key | Action |
| --- | --- |
| Space or K | Play or pause |
| ← or → | Seek five seconds |
| Home or End | Jump to the first or last frame |
| R | Restart |
| M | Mute or unmute |
| F | Toggle fullscreen where supported |

## Run locally

The compiled scene is included. From the repository root, run the following and open [localhost](http://127.0.0.1:8000/).

```sh
python3 -m http.server 8000 --bind 127.0.0.1
```

## How it works

- [rig/](rig/) contains the C++17 geometry, gait, facial animation, props, choreography and camera cues.
- [renderer.js](renderer.js) loads the scene from `scene.wasm`, batches the geometry and runs the WebGL passes.
- [glsl/](glsl/) contains the editable GLSL ES shaders for the scene, lighting, shadows, sky, ambient occlusion, lens focus and final color.
- [player.js](player.js) handles the timeline, playback, seeking and adaptive sampling. [shore.m4a](shore.m4a) contains the music, surf, footsteps, bell and replies.

To rebuild after editing the rig, install Zig 0.14.1 and run `bash build.sh` from the repository root. Set `ZIG` to the Zig executable path if needed. The build targets wasm32-wasi in reactor mode. Changes to JavaScript, CSS and GLSL only need a browser refresh.

## Citation

If you use this repository in your work, please cite it using the BibTeX below or the [citation metadata](CITATION.cff). Please also cite any third-party work you use.

Repository maintained by [Gökay Aydoğan](https://www.researchgate.net/profile/Goekay-Aydogan-2) at [fal.ai](https://fal.ai) ([ORCID](https://orcid.org/0000-0002-2343-9433) · [gokay@fal.ai](mailto:gokay@fal.ai)).

<details>
<summary>📚 <i>BibTeX</i></summary>

```bibtex
@misc{aydogan2026dingshader,
  author       = {Gökay Aydoğan},
  title        = {{DING}},
  year         = {2026},
  howpublished = {\url{https://github.com/gokayfem/ding-shader}},
  note         = {GitHub repository, fal.ai},
  url          = {https://github.com/gokayfem/ding-shader}
}
```

</details>
