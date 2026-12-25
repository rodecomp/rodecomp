#ifndef RAGNAROK_SOURCE_ARCHIVE_GPAKEX_H
#define RAGNAROK_SOURCE_ARCHIVE_GPAKEX_H

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace GPakEx {

  enum CipherDir {
    ENCRYPTION = 0,
    DECRYPTION = 1,
  };

  // INLINED
  template <class T> inline T* PtrAdd(T* pointer, std::ptrdiff_t offset) {
    return pointer ? pointer + offset : nullptr;
  }

  __declspec(noinline) void XorBuffers(std::uint8_t* output, const std::uint8_t* input, const std::uint8_t* mask, unsigned int length);
  void XorBuffers(std::uint8_t* buffer, const std::uint8_t* mask, unsigned int length);
  void ByteReverse(std::uint32_t* output, const std::uint32_t* input, unsigned int byteCount);

  unsigned int CiphertextLength(unsigned int blockSize, unsigned int length, bool pad);
  void IncrementCounterByOne(std::uint8_t* counter, unsigned int size);

  class SecureByteBuffer {
  public:
    /* 0000 */ std::vector<std::uint8_t> m_bytes;

    // OFFSET: 0x006429B0
    // FUNCTION: fn_04822
    ~SecureByteBuffer() {
      SecureZeroMemory(this->m_bytes.data(), this->m_bytes.size());
    }

    // INLINED
    std::uint8_t* data() {
      return this->m_bytes.data();
    }
    // INLINED
    const std::uint8_t* data() const {
      return this->m_bytes.data();
    }
    // INLINED
    unsigned int size() const {
      return this->m_bytes.size();
    }
    // INLINED
    void resize(unsigned int size) {
      this->m_bytes.resize(size);
    }
    // INLINED
    void swap(SecureByteBuffer& other) {
      this->m_bytes.swap(other.m_bytes);
    }
    // INLINED
    std::uint8_t& operator[](unsigned int index) {
      return this->m_bytes[index];
    }
  };

  static_assert(sizeof(SecureByteBuffer) == 12);

  class SecureWordBuffer {
  public:
    /* 0000 */ std::vector<std::uint32_t> m_words;

    // OFFSET: 0x0064A1C0
    // FUNCTION: fn_47483
    ~SecureWordBuffer() {
      SecureZeroMemory(this->m_words.data(), this->m_words.size() * sizeof(std::uint32_t));
    }

    // INLINED
    unsigned long* data() {
      return reinterpret_cast<unsigned long*>(this->m_words.data());
    }
    // INLINED
    const unsigned long* data() const {
      return reinterpret_cast<const unsigned long*>(this->m_words.data());
    }
    // INLINED
    unsigned int size() const {
      return this->m_words.size();
    }
    // OFFSET: 0x0065B700
    // FUNCTION: fn_49778
    void resize(unsigned int size) {
      this->m_words.resize(size);
    }
    // INLINED
    unsigned long& operator[](unsigned int index) {
      return reinterpret_cast<unsigned long&>(this->m_words[index]);
    }
    // INLINED
    unsigned long operator[](unsigned int index) const {
      return this->m_words[index];
    }
  };

  static_assert(sizeof(SecureWordBuffer) == 12);

  template <class T, unsigned int N> class FixedSecureBlock {
  public:
    /* 0000 */ T m_data[N];

    // INLINED
    ~FixedSecureBlock() {
      SecureZeroMemory(this->m_data, sizeof(this->m_data));
    }

    // INLINED
    T& operator[](unsigned int index) {
      return this->m_data[index];
    }
    // INLINED
    const T& operator[](unsigned int index) const {
      return this->m_data[index];
    }
  };

  class BlockCipher {
  public:
    enum Flags {
      XorInput = 1,
      ReverseDirection = 2,
      InBlockIsCounter = 4,
    };

    __declspec(noinline) virtual ~BlockCipher();
    virtual bool IsForwardTransformation() const = 0;
    virtual unsigned int BlockSize() const = 0;
    virtual unsigned int KeyLength() const = 0;
    virtual void SetKey(std::span<const std::uint8_t> key) = 0;
    virtual void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const = 0;
    virtual unsigned int
    AdvancedProcessBlocks(const std::uint8_t* inBlocks, const std::uint8_t* xorBlocks, std::uint8_t* outBlocks, unsigned int length, unsigned int flags) const;
  };

  static_assert(sizeof(BlockCipher) == 4);

  template <CipherDir DIR, class BASE> class BlockCipherFinal : public BASE {
  public:
    // OFFSET: 0x00649930
    // FUNCTION: fn_52553
    // OFFSET: 0x00656E80
    // FUNCTION: fn_52723
    // OFFSET: 0x006499E0
    // FUNCTION: fn_52683
    // OFFSET: 0x00649AF0
    // FUNCTION: fn_52680
    // OFFSET: 0x00649A40
    // FUNCTION: fn_52693
    // OFFSET: 0x00656EE0
    // FUNCTION: fn_52735
    // OFFSET: 0x00656F40
    // FUNCTION: fn_52734
    ~BlockCipherFinal() override = default;
    bool IsForwardTransformation() const override;
  };

  class CipherModeBase {
  public:
    /* 0004 */ BlockCipher* m_cipher;
    /* 0008 */ SecureByteBuffer m_register;
    /* 0014 */ SecureByteBuffer m_buffer;

    // INLINED
    CipherModeBase() : m_cipher(nullptr) {
    }
    virtual ~CipherModeBase();
    virtual bool IsForwardTransformation() const = 0;
    virtual void ResizeBuffers();
    virtual void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) = 0;

    unsigned int BlockSize() const;
    unsigned int KeyLength() const;
    unsigned int CiphertextLength(unsigned int length, bool pad) const;
    unsigned int Process(std::span<const std::uint8_t> input, std::span<std::uint8_t> output, bool pad);
    void SetKey(std::span<const std::uint8_t> key);
    void ResetIV(std::span<const std::uint8_t> iv);
    void SetKeyWithIV(std::span<const std::uint8_t> key, std::span<const std::uint8_t> iv);
  };

  static_assert(sizeof(CipherModeBase) == 0x20);

  class CBC_Encryption : public CipherModeBase {
  public:
    // OFFSET: 0x0064AA50
    // FUNCTION: fn_48473
    ~CBC_Encryption() override = default;
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(CBC_Encryption) == 0x20);

  class CBC_Decryption : public CipherModeBase {
  public:
    /* 0020 */ SecureByteBuffer m_temp;

    CBC_Decryption();
    // OFFSET: 0x0064A9D0
    // FUNCTION: fn_48472
    ~CBC_Decryption() override = default;
    void ResizeBuffers() override;
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(CBC_Decryption) == 0x2C);

  class CFB_Encryption : public CipherModeBase {
  public:
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(CFB_Encryption) == 0x20);

  class CTR_Base : public CipherModeBase {
  public:
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(CTR_Base) == 0x20);

  class CFB_Decryption : public CipherModeBase {
  public:
    /* 0020 */ SecureByteBuffer m_temp;

    CFB_Decryption();
    // OFFSET: 0x0064AAA0
    // FUNCTION: fn_48474
    ~CFB_Decryption() override = default;
    void ResizeBuffers() override;
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(CFB_Decryption) == 0x2C);

  class OFB_Base : public CipherModeBase {
  public:
    OFB_Base();
    // OFFSET: 0x0064AD40
    // FUNCTION: fn_48481
    ~OFB_Base() override = default;
    void ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) override;
  };

  static_assert(sizeof(OFB_Base) == 0x20);

  template <class CIPHER, CipherDir DIR, class BLOCKCIPHER, class MODE> class CipherModeFinal : public MODE {
  public:
    BLOCKCIPHER m_object;

    CipherModeFinal();
    // OFFSET: 0x00649B50
    // FUNCTION: fn_04899
    // OFFSET: 0x00649C50
    // FUNCTION: fn_04900
    // OFFSET: 0x00649D80
    // FUNCTION: fn_04901
    // OFFSET: 0x00649EB0
    // FUNCTION: fn_04902
    // OFFSET: 0x00649FB0
    // FUNCTION: fn_04903
    // OFFSET: 0x00649E30
    // FUNCTION: fn_52752
    // OFFSET: 0x0064A0E0
    // FUNCTION: fn_52582
    // OFFSET: 0x0064A060
    // FUNCTION: fn_52725
    ~CipherModeFinal() override = default;
    bool IsForwardTransformation() const override;
  };

  // OFFSET: 0x006469E0
  // FUNCTION: fn_04885
  // OFFSET: 0x00646A90
  // FUNCTION: fn_04886
  // OFFSET: 0x00646B40
  // FUNCTION: fn_04887
  // OFFSET: 0x00646BE0
  // FUNCTION: fn_04888
  // OFFSET: 0x00646C80
  // FUNCTION: fn_04889
  // OFFSET: 0x00646D90
  // FUNCTION: fn_04890
  // OFFSET: 0x00646E30
  // FUNCTION: fn_04891
  // OFFSET: 0x00646EE0
  // FUNCTION: fn_04892
  // OFFSET: 0x00646F90
  // FUNCTION: fn_04893
  // OFFSET: 0x00647030
  // FUNCTION: fn_04894
  // OFFSET: 0x006470D0
  // FUNCTION: fn_04895
  // OFFSET: 0x006568E0
  // FUNCTION: fn_05074
  // OFFSET: 0x00656980
  // FUNCTION: fn_05075
  // OFFSET: 0x00656A20
  // FUNCTION: fn_05076
  // OFFSET: 0x00656AC0
  // FUNCTION: fn_05077
  template <class CIPHER, CipherDir DIR, class BLOCKCIPHER, class MODE> CipherModeFinal<CIPHER, DIR, BLOCKCIPHER, MODE>::CipherModeFinal() {
    this->m_cipher = &this->m_object;
    this->ResizeBuffers();
  }

  // OFFSET: 0x00654BF0
  // FUNCTION: fn_05033
  // OFFSET: 0x00654C00
  // FUNCTION: fn_05034
  // OFFSET: 0x00654C10
  // FUNCTION: fn_05035
  // OFFSET: 0x00654C20
  // FUNCTION: fn_05036
  // OFFSET: 0x00654C30
  // FUNCTION: fn_05037
  // OFFSET: 0x00654C40
  // FUNCTION: fn_05038
  // OFFSET: 0x00654C50
  // FUNCTION: fn_05039
  // OFFSET: 0x00659AF0
  // FUNCTION: fn_45528
  // OFFSET: 0x00659B00
  // FUNCTION: fn_45529
  // OFFSET: 0x00659B10
  // FUNCTION: fn_45530
  template <CipherDir DIR, class BASE> bool BlockCipherFinal<DIR, BASE>::IsForwardTransformation() const {
    return DIR == ENCRYPTION;
  }

  // OFFSET: 0x00654C60
  // FUNCTION: fn_05040
  // OFFSET: 0x00654C70
  // FUNCTION: fn_05041
  // OFFSET: 0x00654C80
  // FUNCTION: fn_05042
  // OFFSET: 0x00654C90
  // FUNCTION: fn_05043
  // OFFSET: 0x00654CA0
  // FUNCTION: fn_05044
  // OFFSET: 0x00654CB0
  // FUNCTION: fn_05045
  // OFFSET: 0x00654CC0
  // FUNCTION: fn_05046
  // OFFSET: 0x00654CD0
  // FUNCTION: fn_05047
  // OFFSET: 0x00654CE0
  // FUNCTION: fn_05048
  // OFFSET: 0x00654CF0
  // FUNCTION: fn_05049
  // OFFSET: 0x00654D00
  // FUNCTION: fn_05050
  // OFFSET: 0x00659B20
  // FUNCTION: fn_45531
  // OFFSET: 0x00659B30
  // FUNCTION: fn_45532
  // OFFSET: 0x00659B40
  // FUNCTION: fn_45533
  // OFFSET: 0x00659B50
  // FUNCTION: fn_45534
  template <class CIPHER, CipherDir DIR, class BLOCKCIPHER, class MODE> bool CipherModeFinal<CIPHER, DIR, BLOCKCIPHER, MODE>::IsForwardTransformation() const {
    return DIR == ENCRYPTION;
  }

  class GOST {
  public:
    class Base : public BlockCipher {
    public:
      static const std::uint8_t s_sbox[8][16];
      static bool s_sTableCalculated;
      static unsigned int s_sTable[4][256];

      static void PrecalculateSTable();

      /* 0004 */ FixedSecureBlock<std::uint32_t, 8> m_key{};

      // OFFSET: 0x00657580
      // FUNCTION: fn_52552
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x006577B0
      // FUNCTION: fn_52699
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      // OFFSET: 0x006575E0
      // FUNCTION: fn_52719
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(GOST::Base) == 0x24);

  class IDEA {
  public:
    enum {
      ROUNDS = 8,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ FixedSecureBlock<std::uint32_t, 6 * ROUNDS + 4> m_key{};

      // OFFSET: 0x0064A970
      // FUNCTION: fn_48471
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;

      void DeKey();
      void EnKey(const std::uint8_t* userKey);
    };
  };

  static_assert(sizeof(IDEA::Base) == 0xD4);

  class RC6 {
  public:
    enum {
      ROUNDS = 20,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ SecureWordBuffer m_sTable;

      // OFFSET: 0x0064A730
      // FUNCTION: fn_04908
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x0064AB80
      // FUNCTION: fn_48476
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(RC6::Base) == 0x10);

  class RC5 {
  public:
    enum {
      ROUNDS = 20,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ SecureWordBuffer m_sTable;

      // OFFSET: 0x0064A880
      // FUNCTION: fn_04909
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x0064AC90
      // FUNCTION: fn_48479
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(RC5::Base) == 0x10);

  class TEA {
  public:
    enum {
      ROUNDS = 16,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ FixedSecureBlock<std::uint32_t, 4> m_k{};

      // OFFSET: 0x0064A7C0
      // FUNCTION: fn_48468
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x0064ABD0
      // FUNCTION: fn_48477
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(TEA::Base) == 0x14);

  class XTEA {
  public:
    enum {
      ROUNDS = 16,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ FixedSecureBlock<std::uint32_t, 4> m_k{};

      // OFFSET: 0x0064A910
      // FUNCTION: fn_48470
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x0064ACE0
      // FUNCTION: fn_48480
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(XTEA::Base) == 0x14);

  class ThreeWay {
  public:
    enum {
      ROUNDS = 11,
    };

    class Base : public BlockCipher {
    public:
      /* 0004 */ FixedSecureBlock<std::uint32_t, 3> m_k{};

      // OFFSET: 0x0064A820
      // FUNCTION: fn_48469
      ~Base() override = default;
      unsigned int BlockSize() const override;
      unsigned int KeyLength() const override;
      void SetKey(std::span<const std::uint8_t> key) override;
    };

    class Enc : public Base {
    public:
      // OFFSET: 0x0064AC30
      // FUNCTION: fn_48478
      ~Enc() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };

    class Dec : public Base {
    public:
      // OFFSET: 0x0064AB20
      // FUNCTION: fn_48475
      ~Dec() override = default;
      void ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const override;
    };
  };

  static_assert(sizeof(ThreeWay::Base) == 0x10);

}

#endif
