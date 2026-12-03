# Box2D for At

At bindings for the Box2D 3.1 world, body, rectangular shape, and contact and sensor event APIs used by Warlock. Start with Box2D’s default definitions before changing individual fields. Event arrays belong to the world and are valid only until the next step or world mutation.

Install Box2D 3.1.1 and check that `pkg-config --modversion box2d` finds it. Upstream’s CMake install exports a CMake package. If your distribution omits the pkg-config file, generate one for your installation (adjust both paths for your machine).

```sh
prefix=/usr/local
libdir="$prefix/lib"
mkdir -p "$HOME/.local/lib/pkgconfig"
sed -e "s|@PREFIX@|$prefix|g" -e "s|@LIBDIR@|$libdir|g" tools/box2d.pc.in > "$HOME/.local/lib/pkgconfig/box2d.pc"
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
```

Run `ap add phiblade/box2d-at --as box2d` in an At project and use `import box2d`. Native names are also available under `box2d.raw`.

Run `sh tests/run.sh` to exercise native wall contacts, sensor events, and body destruction in both build profiles.
