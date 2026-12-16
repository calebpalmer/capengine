#!/bin/bash
export CP_ASSETFOLDER=build/postapoc_resources
export CAPENGINE_DEBUG=true

if [[ "$1" == "--debug" ]]; then
    gdb --args build/bin/postapoc
else
    build/bin/postapoc
fi


