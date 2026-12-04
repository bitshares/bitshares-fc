#pragma once
#include <cstring>

#include <boost/endian/buffers.hpp>
#include <fc/fwd.hpp>
#include <fc/io/raw_fwd.hpp>
#include <fc/reflect/typename.hpp>

namespace fc{
class sha512;
class sha256;

class ripemd160
{
  public:
    ripemd160();
    explicit ripemd160( const string& hex_str );

    string str()const;
    explicit operator string()const;

    char*    data()const;
    static constexpr size_t data_size() { return 160/8; }

    static ripemd160 hash( const fc::sha512& h );
    static ripemd160 hash( const fc::sha256& h );
    static ripemd160 hash( const char* d, uint32_t dlen );
    static ripemd160 hash( const string& );

    template<typename T>
    static ripemd160 hash( const T& t ) 
    { 
      ripemd160::encoder e; 
      fc::raw::pack(e,t);
      return e.result(); 
    } 

    class encoder 
    {
      public:
        encoder();
        ~encoder();

        void write( const char* d, uint32_t dlen );
        void put( char c ) { write( &c, 1 ); }
        void reset();
        ripemd160 result();

      private:
        class            impl;
        fc::fwd<impl,96> my;
    };

    template<typename T>
    inline friend T& operator<<( T& ds, const ripemd160& ep ) {
      ds.write( ep.data(), sizeof(ep) );
      return ds;
    }

    template<typename T>
    inline friend T& operator>>( T& ds, ripemd160& ep ) {
      ds.read( ep.data(), sizeof(ep) );
      return ds;
    }
    friend ripemd160 operator << ( const ripemd160& h1, uint32_t i       );
    friend bool      operator == ( const ripemd160& h1, const ripemd160& h2 );
    friend bool      operator != ( const ripemd160& h1, const ripemd160& h2 );
    friend ripemd160 operator ^  ( const ripemd160& h1, const ripemd160& h2 );
    friend bool      operator >= ( const ripemd160& h1, const ripemd160& h2 );
    friend bool      operator >  ( const ripemd160& h1, const ripemd160& h2 );
    friend bool      operator <  ( const ripemd160& h1, const ripemd160& h2 );

    boost::endian::little_uint32_buf_t _hash[5];
};

namespace raw {

   template<typename T>
   inline void pack( T& ds, const ripemd160& ep, uint32_t _max_depth ) {
      ds << ep;
   }

   template<typename T>
   inline void unpack( T& ds, ripemd160& ep, uint32_t _max_depth ) {
      ds >> ep;
   }

}

  class variant;
  void to_variant( const ripemd160& bi, variant& v, uint32_t max_depth );
  void from_variant( const variant& v, ripemd160& bi, uint32_t max_depth );

  typedef ripemd160 uint160_t;
  typedef ripemd160 uint160;

  template<> struct get_typename<uint160_t>    { static const char* name()  { return "uint160_t";  } };

} // namespace fc

namespace std
{
    template<>
    struct hash<fc::ripemd160>
    {
       size_t operator()( const fc::ripemd160& s )const
       {
          // Historically this returned the first sizeof(size_t) bytes of the
          // digest read as a native size_t via a C-style pointer cast. That
          // cast is undefined behavior: it may be misaligned and it violates
          // strict aliasing (UBSan reports a misaligned load here).
          //
          // Copy the very same bytes into a properly aligned size_t instead.
          // The returned value is bit-for-bit identical on every platform, so
          // existing bucket placement / performance behavior is retained; only
          // the undefined load is removed.
          size_t result;
          std::memcpy( &result, &s, sizeof( result ) );
          return result;
       }
    };
}
