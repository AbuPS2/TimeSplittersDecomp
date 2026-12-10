# TimeSplitters decompilation

A matching decompilation of *TimeSplitters* for the PlayStation 2.

> **This repository contains no game content.** You must supply a legally acquired disc dump. Builds are verified against the SHA256 of its program.

## Progress

<!-- progress -->
<pre><code>all    [█░░░░░░░░░░░░░░░░░░░]   5.14%  404,009 of 7,859,454 bytes</code><br><code>us     [█░░░░░░░░░░░░░░░░░░░]   5.17%  134,765 of 2,606,981 bytes</code><br><code>us110  [█░░░░░░░░░░░░░░░░░░░]   5.30%  134,483 of 2,538,278 bytes</code><br><code>eu     [░░░░░░░░░░░░░░░░░░░░]   4.97%  134,761 of 2,714,195 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-us.svg" width="720"></a>

| us (SLUS-20090, North America). NTSC release, v2.00. SHA256 `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2` |
|---|
| <pre><code>code      [██░░░░░░░░░░░░░░░░░░]  11.13%  108,972 of 978,924</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.27%  25,793 of 789,700</code><br><code>functions [█████████░░░░░░░░░░░]  46.80%  1,249 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,273</code></pre> |

| us110 (SLUS-20090, North America). NTSC release, v1.10. SHA256 `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8` |
|---|
| <pre><code>code      [██░░░░░░░░░░░░░░░░░░]  11.23%  107,440 of 956,756</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.54%  27,043 of 764,504</code><br><code>functions [█████████░░░░░░░░░░░]  47.10%  1,233 of 2,618</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 816,934</code></pre> |

| eu (SLES-50078, Europe). PAL release (EnFrDeEsIt), v1.00. SHA256 `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb` |
|---|
| <pre><code>code      [██░░░░░░░░░░░░░░░░░░]  11.12%  108,968 of 979,820</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   2.88%  25,793 of 895,924</code><br><code>functions [█████████░░░░░░░░░░░]  46.76%  1,248 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,367</code></pre> |
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.9 ee-991111](https://github.com/decompme/compilers)
- [GNU binutils](https://www.gnu.org/software/binutils/)
<!-- /dependencies -->
