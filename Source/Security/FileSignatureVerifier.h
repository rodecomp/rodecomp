#ifndef RAGNAROK_SOURCE_SECURITY_FILESIGNATUREVERIFIER_H
#define RAGNAROK_SOURCE_SECURITY_FILESIGNATUREVERIFIER_H

#include <cstddef>
#include <windows.h>
#include <wincrypt.h>

struct FileSignatureFooter {
  /* 0000 */ DWORD startMarker;
  /* 0004 */ DWORD fileNameSize;
  /* 0008 */ DWORD signatureSize;
  /* 000C */ DWORD endMarker;
};

class FileSignatureVerifier {
public:
  /* 0000 */ HCRYPTPROV provider;
  /* 0004 */ BYTE* fileData;
  /* 0008 */ DWORD contentSize;
  /* 000C */ HCRYPTHASH hash;
  /* 0010 */ HCRYPTKEY publicKey;
  /* 0014 */ BYTE* signature;
  /* 0018 */ DWORD signatureSize;
  /* 001C */ bool hasSignature;
  /* 0020 */ DWORD signatureBlockSize;
  /* 0024 */ DWORD fileSize;
  /* 0028 */ FileSignatureFooter footer;
  /* 0038 */ DWORD fileNameSize;
  /* 003C */ HCRYPTKEY secondaryKey;
  /* 0040 */ HCRYPTHASH secondaryHash;
  /* 0044 */ DWORD error;

  FileSignatureVerifier();
  ~FileSignatureVerifier();

  bool VerifyBuffer(const WCHAR* fileName, const BYTE* data, DWORD dataSize, bool verifyFileName);
  __declspec(noinline) bool VerifyFile(const WCHAR* fileName, bool verifyFileName);
  bool VerifyBuffer(const char* fileName, const BYTE* data, DWORD dataSize, bool verifyFileName);
  bool VerifyFile(const char* fileName, bool verifyFileName);
};

typedef char FileSignatureFooterLayoutCheck[(sizeof(FileSignatureFooter) == 0x10) ? 1 : -1];
typedef char FileSignatureFooter_fileNameSizeLayoutCheck[(offsetof(FileSignatureFooter, fileNameSize) == 0x04) ? 1 : -1];
typedef char FileSignatureFooter_signatureSizeLayoutCheck[(offsetof(FileSignatureFooter, signatureSize) == 0x08) ? 1 : -1];
typedef char FileSignatureFooter_endMarkerLayoutCheck[(offsetof(FileSignatureFooter, endMarker) == 0x0C) ? 1 : -1];
typedef char FileSignatureVerifierLayoutCheck[(sizeof(FileSignatureVerifier) == 0x48) ? 1 : -1];
typedef char FileSignatureVerifier_providerLayoutCheck[(offsetof(FileSignatureVerifier, provider) == 0x00) ? 1 : -1];
typedef char FileSignatureVerifier_fileDataLayoutCheck[(offsetof(FileSignatureVerifier, fileData) == 0x04) ? 1 : -1];
typedef char FileSignatureVerifier_contentSizeLayoutCheck[(offsetof(FileSignatureVerifier, contentSize) == 0x08) ? 1 : -1];
typedef char FileSignatureVerifier_hashLayoutCheck[(offsetof(FileSignatureVerifier, hash) == 0x0C) ? 1 : -1];
typedef char FileSignatureVerifier_publicKeyLayoutCheck[(offsetof(FileSignatureVerifier, publicKey) == 0x10) ? 1 : -1];
typedef char FileSignatureVerifier_signatureLayoutCheck[(offsetof(FileSignatureVerifier, signature) == 0x14) ? 1 : -1];
typedef char FileSignatureVerifier_signatureSizeLayoutCheck[(offsetof(FileSignatureVerifier, signatureSize) == 0x18) ? 1 : -1];
typedef char FileSignatureVerifier_hasSignatureLayoutCheck[(offsetof(FileSignatureVerifier, hasSignature) == 0x1C) ? 1 : -1];
typedef char FileSignatureVerifier_signatureBlockSizeLayoutCheck[(offsetof(FileSignatureVerifier, signatureBlockSize) == 0x20) ? 1 : -1];
typedef char FileSignatureVerifier_fileSizeLayoutCheck[(offsetof(FileSignatureVerifier, fileSize) == 0x24) ? 1 : -1];
typedef char FileSignatureVerifier_footerLayoutCheck[(offsetof(FileSignatureVerifier, footer) == 0x28) ? 1 : -1];
typedef char FileSignatureVerifier_fileNameSizeLayoutCheck[(offsetof(FileSignatureVerifier, fileNameSize) == 0x38) ? 1 : -1];
typedef char FileSignatureVerifier_secondaryKeyLayoutCheck[(offsetof(FileSignatureVerifier, secondaryKey) == 0x3C) ? 1 : -1];
typedef char FileSignatureVerifier_secondaryHashLayoutCheck[(offsetof(FileSignatureVerifier, secondaryHash) == 0x40) ? 1 : -1];
typedef char FileSignatureVerifier_errorLayoutCheck[(offsetof(FileSignatureVerifier, error) == 0x44) ? 1 : -1];

#endif
