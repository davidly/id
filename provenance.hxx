// Read selected C2PA fields for display. Only the external verifier can establish trust.
// JPEG reassembly supplies the contents of the outer jumb; other containers include it.
#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include <map>
#include <set>

namespace provenance
{
using std::string;
using std::vector;
using std::find;

struct Value
{
    int type = -1;
    unsigned long long number = 0;
    string text;
    vector<Value> items;

    const Value & field( const char * key ) const
    {
        static const Value absent;
        if ( type == 5 )
            for ( size_t i = 0; i + 1 < items.size(); i += 2 )
                if ( items[i].text == key ) return items[i+1];
        return absent;
    }
};

// Only keep short text, integer indices and the shape of arrays/maps. Skip blobs
// (including hashes), never recurse into them as if they were assertions.
struct Reader
{
    const BYTE * p;
    const BYTE * end;
    size_t & budget;

    bool read( Value & v, unsigned depth = 0 )
    {
        if ( p == end || depth > 24 || !budget ) return false;
        --budget;
        const unsigned head = *p++;
        v.type = head >> 5;
        unsigned info = head & 31;
        const bool indefinite = info == 31;
        if ( indefinite && v.type != 4 && v.type != 5 ) return false;
        unsigned long long n = info;
        if ( info >= 24 && !indefinite )
        {
            if ( info > 27 ) return false;
            n = 0;
            for ( unsigned i = 0; i < (1u << (info - 24)); i++ )
            {
                if ( p == end ) return false;
                n = n * 256 + *p++;
            }
        }
        if ( v.type == 6 ) return read( v, depth + 1 ); // tagged timestamp, etc.
        if ( v.type == 2 || v.type == 3 )
        {
            if ( n > (size_t)(end - p) ) return false;
            if ( v.type == 3 && n && n <= 1024 &&
                 MultiByteToWideChar( CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)p, (int)n, NULL, 0 ) )
            {
                v.text.assign( (const char *)p, (size_t)n );
                for ( char & c : v.text )
                    if ( (unsigned char)c < 32 || c == 127 ) c = ' ';
            }
            p += (size_t)n;
        }
        else if ( v.type == 4 || v.type == 5 )
        {
            for ( size_t i = 0; indefinite || i < n; i++ )
            {
                if ( p == end ) return false;
                if ( indefinite && *p == 255 ) { ++p; break; }
                for ( int part = 0; part < (v.type == 5 ? 2 : 1); part++ )
                {
                    v.items.emplace_back();
                    if ( !read( v.items.back(), depth + 1 ) ) return false;
                }
            }
        }
        else if ( v.type == 0 ) v.number = n;
        return true;
    }
};

struct Box
{
    const BYTE * begin;
    const BYTE * end;
    string type;

    bool next( Box & child )
    {
        const size_t available = end - begin;
        if ( available < 8 ) return false;
        unsigned long long size = 0;
        for ( int i = 0; i < 4; i++ ) size = size * 256 + begin[i];
        size_t header = 8;
        if ( size == 1 )
        {
            if ( available < 16 ) return false;
            header = 16;
            size = 0;
            for ( int i = 8; i < 16; i++ ) size = size * 256 + begin[i];
        }
        if ( !size ) size = available;
        if ( size < header || size > available ) return false;
        child = { begin + header, begin + (size_t)size, string( (const char *)begin + 4, 4 ) };
        begin = child.end;
        return true;
    }
};

struct Manifest
{
    string label;
    vector<Value> actions, claims, ingredients;
};

struct Store
{
    vector<Manifest> manifests;
    Value standalone; // bare source type in a store without a manifest
    size_t budget = 65536;

    bool boxes( Box parent, unsigned depth = 0, Manifest * manifest = nullptr )
    {
        if ( depth > 8 ) return false;
        Box child;
        string label;
        bool store = false;
        while ( parent.begin != parent.end )
        {
            if ( !budget || !parent.next( child ) ) return false;
            --budget;
            if ( child.type == "jumd" && child.end - child.begin >= 18 )
            {
                string kind( (const char *)child.begin, 4 );
                if ( !(child.begin[16] & 2) ) continue;
                const BYTE * first = child.begin + 17;
                const BYTE * last = find( first, child.end, 0 );
                if ( last == child.end || last - first > 512 ) return false;
                label.assign( (const char *)first, last - first );
                store = kind == "c2pa";
                if ( kind == "c2ma" || kind == "c2um" )
                {
                    if ( manifest || manifests.size() >= 256 ) return false;
                    manifests.emplace_back();
                    manifest = &manifests.back();
                    manifest->label = label;
                }
            }
            else if ( child.type == "jumb" )
            {
                if ( !boxes( child, depth + 1, manifest ) ) return false;
            }
            else if ( child.type == "cbor" )
            {
                vector<Value> * target = nullptr;
                if ( manifest )
                {
                    const auto name = label.substr( 0, label.find( "__" ) );
                    if ( name == "c2pa.actions" || name == "c2pa.actions.v2" )
                        target = &manifest->actions;
                    else if ( name == "c2pa.claim" || name == "c2pa.claim.v2" )
                        target = &manifest->claims;
                    else if ( name == "c2pa.ingredient" || name == "c2pa.ingredient.v2" || name == "c2pa.ingredient.v3" )
                        target = &manifest->ingredients;
                    else continue;
                }
                else if ( !store ) continue;

                Value value;
                Reader r{ child.begin, child.end, budget };
                if ( !r.read( value ) || r.p != r.end || value.type != 5 ) return false;
                if ( target ) target->push_back( std::move( value ) );
                else standalone = std::move( value );
            }
        }
        return true;
    }
};
} // namespace provenance
