#!/usr/bin/env bash
# Run inside the laptop Humble container, with the repository on a volume.
set -eo pipefail
source /opt/ros/humble/setup.bash
root="$(cd "$(dirname "$0")/.." && pwd)"
deps="${MINI_BURRO_DEPS:-/ros2_ws/mini_burro_deps}"
jobs="${JOBS:-2}"
mkdir -p "$deps"
touch "$deps/COLCON_IGNORE"

checkout() {
    local dir=$1 url=$2 rev=$3
    if [[ ! -d "$dir/.git" ]]; then
        git init -q "$dir"
        git -C "$dir" remote add origin "$url"
    fi
    if ! git -C "$dir" rev-parse --verify HEAD >/dev/null 2>&1; then
        git -C "$dir" fetch --depth 1 origin "$rev"
        git -C "$dir" checkout --detach FETCH_HEAD
    fi
    if [[ "$(git -C "$dir" rev-parse HEAD)" != "$rev" ]]; then
        echo "Unexpected revision in $dir. Choose a fresh MINI_BURRO_DEPS directory." >&2
        exit 1
    fi
}
build() {
    local dir=$1
    shift
    cmake -S "$dir" -B "$dir/build" -DCMAKE_BUILD_TYPE=Release "$@"
    cmake --build "$dir/build" -j "$jobs"
}

pango="$deps/Pangolin"
export ORB_SLAM3_ROOT="$deps/ORB_SLAM3"
orb="$ORB_SLAM3_ROOT"
checkout "$pango" https://github.com/stevenlovegrove/Pangolin.git aff6883c83f3fd7e8268a9715e84266c42e2efe3
checkout "$orb" https://github.com/UZ-SLAMLab/ORB_SLAM3.git 4452a3c4ab75b1cde34e5505a36ec3f9edcdc4c4
build "$pango" -DBUILD_TOOLS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_PANGOLIN_PYTHON=OFF \
    -DCMAKE_INSTALL_PREFIX="$deps/prefix"
cmake --install "$pango/build"
export CMAKE_PREFIX_PATH="$deps/prefix:$CMAKE_PREFIX_PATH"
export LD_LIBRARY_PATH="$deps/prefix/lib:$orb/lib:$orb/Thirdparty/DBoW2/lib:$orb/Thirdparty/g2o/lib:${LD_LIBRARY_PATH:-}"
# The pinned upstream project sets -std=c++11. Pangolin requires C++17.
sed -i 's/-std=c++11/-std=c++17/g' "$orb/CMakeLists.txt"
build "$orb/Thirdparty/DBoW2"
cmake -S "$orb" -B "$orb/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17
cmake --build "$orb/build" --target ORB_SLAM3 -j "$jobs"
if [[ ! -s "$orb/Vocabulary/ORBvoc.txt" ]]; then
    tar -xzf "$orb/Vocabulary/ORBvoc.txt.tar.gz" -C "$orb/Vocabulary"
fi
test -s "$orb/Vocabulary/ORBvoc.txt"
cd "$root/laptop_ws"
colcon build --packages-select mini_burro_slam --cmake-args -DORB="$orb" -DCMAKE_BUILD_TYPE=Release
