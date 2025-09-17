#include <openssl/core_names.h>
#include <openssl/decoder.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

#include <QFile>
#include <QtDebug>
#include <qrsaencryption.h>

constexpr auto g_pubkeyfilename = "key.pub";
constexpr auto g_privkeyfilename = "key.priv";

struct Keys
{
    QByteArray pubKey;
    QByteArray privKey;
};

Keys generateKeyPair();
QString encodeOld(const QString &source, const QByteArray &pubKey);
QString decodeOld(const QString &encoded, const QByteArray &privKey);
QByteArray encode(const QString &source, QByteArray &pubKey);
QString decode(const QByteArray &encoded, const QByteArray &privKey);
EVP_PKEY *get_key(OSSL_LIB_CTX *libctx, const char *propq, const QByteArray &key, int publickey);
void set_optional_params(OSSL_PARAM *p, const char *propq);

int main(int argc, char *argv[])
{
    QRSAEncryption e(QRSAEncryption::Rsa::RSA_1024);
    QByteArray pubKey, privKey;
    e.generatePairKey(pubKey, privKey);
    QFile file("/home/anton/temp/HM/pubKey");
    if (file.open(QIODevice::ReadOnly))
    {
        // pubKey = file.readAll();
        QByteArray ba = e.encode("Admin", pubKey);
        QByteArray dec = e.decode(ba, privKey);
        qDebug() << pubKey.toHex() << "\n" << privKey.toHex() << "\n" << ba << "\n" << dec;
    }

    qDebug() << "-------------";

    Keys keys = generateKeyPair();
    // QFile pubKeyfile("pubKey");
    // pubKeyfile.open(QIODevice::WriteOnly);
    // pubKeyfile.write(keys.pubKey);
    // pubKeyfile.close();
    // QFile privKeyfile("privKey");
    // privKeyfile.open(QIODevice::WriteOnly);
    // privKeyfile.write(keys.privKey);
    // privKeyfile.close();
    QFile fp("pubKeyExt");
    fp.open(QIODevice::ReadOnly);
    keys.pubKey = fp.readAll();
    fp.close();
    QFile fp2("privKeyExt");
    fp2.open(QIODevice::ReadOnly);
    keys.privKey = fp2.readAll();
    fp2.close();
    QByteArray encoded = encode("Admin", keys.pubKey);
    QString decoded = decode(encoded, keys.privKey);
    qDebug() << "PubKey: " << keys.pubKey << "\nPrivKey: " << keys.privKey;
    qDebug() << "Encoded: " << encoded.toHex() << "\nDecoded: " << decoded;
    QFile outfile("encoded");
    outfile.open(QIODevice::WriteOnly);
    outfile.write(encoded.toBase64());
    outfile.close();
    return 0;
}

Keys generateKeyPair()
{
    EVP_PKEY *pkey;
    Keys keys;
    pkey = EVP_RSA_gen(2048);
    try
    {
        BIO *bio = BIO_new(BIO_s_mem());
        if (!bio)
            throw "Cannot create BIO";
        if (!PEM_write_bio_PrivateKey(bio, pkey, NULL, NULL, 0, NULL, NULL))
            throw "Error while writing BIO";
        int pem_pkey_size = BIO_pending(bio);
        char *pem_pkey = (char *)calloc((pem_pkey_size) + 1, 1);
        BIO_read(bio, pem_pkey, pem_pkey_size);
        keys.privKey = QByteArray(pem_pkey, pem_pkey_size);
        BIO_free_all(bio);
        OPENSSL_free(pem_pkey);
        bio = BIO_new(BIO_s_mem());
        if (!bio)
            throw "Cannot create BIO";
        if (!PEM_write_bio_PUBKEY(bio, pkey))
            throw "Error while writing BIO";
        pem_pkey_size = BIO_pending(bio);
        pem_pkey = (char *)calloc((pem_pkey_size) + 1, 1);
        BIO_read(bio, pem_pkey, pem_pkey_size);
        keys.pubKey = QByteArray(pem_pkey, pem_pkey_size);
        BIO_free_all(bio);
        OPENSSL_free(pem_pkey);
        EVP_PKEY_free(pkey);
        return keys;
    }
    catch (const char *msg)
    {
        qDebug() << msg;
        return Keys();
    }
    catch (...)
    {
        qDebug() << "Unknown exception";
        return Keys();
    }
}

QByteArray encode(const QString &source, QByteArray &pubKey)
{
    const char *propq = NULL;
    EVP_PKEY_CTX *ctx = NULL;
    EVP_PKEY *pub_key = NULL;
    OSSL_PARAM params[5];
    OSSL_LIB_CTX *libctx = NULL;
    unsigned char *encoded = NULL;
    size_t encsize = 0;
    QByteArray sourceba = source.toUtf8();
    size_t size = sourceba.size();
    const char *sourcebac = sourceba.constData();
    const unsigned char *sourcebacc = reinterpret_cast<const unsigned char *>(sourcebac);

    /* Get public key */
    try
    {
        pub_key = get_key(libctx, propq, pubKey, true);
        if (pub_key == NULL)
            throw "Get public key failed";
        // FILE *fp;
        // fp = fopen(g_pubkeyfilename, "wb");
        // PEM_write_PUBKEY(fp, pub_key);
        // fclose(fp);
        // fp = fopen(g_privkeyfilename, "wb");
        // PEM_write_PrivateKey(fp, pub_key, NULL, NULL, 0, NULL, NULL);
        // fclose(fp);
        ctx = EVP_PKEY_CTX_new_from_pkey(libctx, pub_key, propq);
        if (ctx == NULL)
            throw "EVP_PKEY_CTX_new_from_pkey() failed";
        set_optional_params(params, propq);
        /* If no optional parameters are required then NULL can be passed */
        int ret = EVP_PKEY_encrypt_init_ex(ctx, params);
        if (ret <= 0)
            throw "EVP_PKEY_encrypt_init_ex() failed";
        ;
        /* Calculate the size required to hold the encrypted data */
        if (EVP_PKEY_encrypt(ctx, NULL, &encsize, sourcebacc, size) <= 0)
            throw "EVP_PKEY_encrypt() failed";
        encoded = static_cast<unsigned char *>(OPENSSL_zalloc(encsize));
        if (encoded == NULL)
            throw "Malloc failed";
        if (EVP_PKEY_encrypt(ctx, encoded, &encsize, sourcebacc, size) <= 0)
            throw "EVP_PKEY_encrypt() failed";

        QByteArray ba(reinterpret_cast<char *>(encoded), encsize);

        OPENSSL_free(encoded);
        EVP_PKEY_free(pub_key);
        EVP_PKEY_CTX_free(ctx);

        return ba;
    }
    catch (const char *msg)
    {
        qDebug() << msg;
        OPENSSL_free(encoded);
        EVP_PKEY_free(pub_key);
        EVP_PKEY_CTX_free(ctx);
        return QByteArray();
    }
    catch (...)
    {
        qDebug() << "some strange exception";
        return QByteArray();
    }
}

EVP_PKEY *get_key(OSSL_LIB_CTX *libctx, const char *propq, const QByteArray &key, int publickey)
{
    OSSL_DECODER_CTX *dctx = NULL;
    EVP_PKEY *pkey = NULL;
    int selection;
    const unsigned char *data;
    size_t data_len;
    const char *keyc = key.constData();

    selection = (publickey) ? EVP_PKEY_PUBLIC_KEY : EVP_PKEY_KEYPAIR;
    data = reinterpret_cast<const unsigned char *>(keyc);
    data_len = key.size();

    dctx = OSSL_DECODER_CTX_new_for_pkey(&pkey, "PEM", NULL, "RSA", selection, libctx, propq);
    (void)OSSL_DECODER_from_data(dctx, &data, &data_len);
    OSSL_DECODER_CTX_free(dctx);
    return pkey;
}

void set_optional_params(OSSL_PARAM *p, const char *propq)
{
    // static unsigned char label[] = "label";
    // const char *padMode = OSSL_PKEY_RSA_PAD_MODE_PKCSV15;
    // char digest[] = "SHA256";

    *p++ = OSSL_PARAM_construct_utf8_string(
        OSSL_ASYM_CIPHER_PARAM_PAD_MODE, (char *)(OSSL_PKEY_RSA_PAD_MODE_PKCSV15), 0);
    // *p++ = OSSL_PARAM_construct_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL, label, sizeof(label));
    *p++ = OSSL_PARAM_construct_utf8_string(OSSL_ASYM_CIPHER_PARAM_OAEP_DIGEST, (char *)("SHA256"), 0);
    if (propq != NULL)
        *p++ = OSSL_PARAM_construct_utf8_string(OSSL_ASYM_CIPHER_PARAM_OAEP_DIGEST_PROPS, (char *)propq, 0);

    *p = OSSL_PARAM_construct_end();
}

QString decode(const QByteArray &encoded, const QByteArray &privKey)
{
    int ret = 0;
    const char *propq = NULL;
    EVP_PKEY_CTX *ctx = NULL;
    EVP_PKEY *priv_key = NULL;
    OSSL_PARAM params[5];
    OSSL_LIB_CTX *libctx = NULL;
    unsigned char *decoded = NULL;
    size_t decsize = 0;
    QByteArray sourceba = encoded;
    size_t size = sourceba.size();
    const char *sourcebac = sourceba.constData();
    const unsigned char *sourcebacc = reinterpret_cast<const unsigned char *>(sourcebac);

    try
    {
        /* Get private key */
        priv_key = get_key(libctx, propq, privKey, false);
        if (priv_key == NULL)
            throw "Get private key failed";
        ctx = EVP_PKEY_CTX_new_from_pkey(libctx, priv_key, propq);
        if (ctx == NULL)
            throw "EVP_PKEY_CTX_new_from_pkey() failed";
        /* The parameters used for encryption must also be used for decryption */
        set_optional_params(params, propq);
        /* If no optional parameters are required then NULL can be passed */
        if (EVP_PKEY_decrypt_init_ex(ctx, NULL) <= 0)
            throw "EVP_PKEY_decrypt_init_ex() failed";
        /* Calculate the size required to hold the decrypted data */
        if (EVP_PKEY_decrypt(ctx, NULL, &decsize, sourcebacc, size) <= 0)
            throw "EVP_PKEY_decrypt() failed";
        decoded = static_cast<unsigned char *>(OPENSSL_zalloc(decsize));
        if (decoded == NULL)
            throw "Malloc failed";
        if (EVP_PKEY_decrypt(ctx, decoded, &decsize, sourcebacc, size) <= 0)
            throw "EVP_PKEY_decrypt() failed";

        QString decodedstr = QString(reinterpret_cast<char *>(decoded));
        OPENSSL_free(decoded);
        EVP_PKEY_free(priv_key);
        EVP_PKEY_CTX_free(ctx);

        return decodedstr;
    }
    catch (const char *msg)
    {
        qDebug() << msg;
        OPENSSL_free(decoded);
        EVP_PKEY_free(priv_key);
        EVP_PKEY_CTX_free(ctx);
        return QString();
    }
    catch (...)
    {
        qDebug() << "some strange exception";
        return QString();
    }
}
