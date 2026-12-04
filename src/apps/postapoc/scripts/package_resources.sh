#!/bin/bash

# set current working directory
cd "$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd -P)" || exit 1

# copy tiled resources
cp ../resources/raw/tiled/dev_new.tmj ../resources/maps/
cp ../resources/raw/tiled/placeholders_new.tsj ../resources/maps/
cp ../resources/raw/tiled/placeholdertiles.png ../resources/maps/

# copy aseprite resources
cp ../resources/raw/aseprite/player.png ../resources/sprites/
