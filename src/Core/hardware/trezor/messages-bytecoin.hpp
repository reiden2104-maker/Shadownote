#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace hw { namespace trezor { namespace messages { namespace shadownote {

struct ShadowNoteStartRequest {};

struct ShadowNoteStartResponse {
	std::string version;
	std::string wallet_key;
	std::string A_plus_sH;
	std::string v_mul_A_plus_sH;
	std::string view_public_key;
};

struct ShadowNoteScanOutputsRequest {
	std::vector<std::string> output_public_key;
};

struct ShadowNoteScanOutputsResponse {
	std::vector<std::string> Pv;
};

struct ShadowNoteGenerateKeyimageRequest {
	std::string output_secret_hash_arg;
	uint32_t address_index = 0;
};

struct ShadowNoteGenerateKeyimageResponse {
	std::string keyimage;
};

struct ShadowNoteGenerateOutputSeedRequest {
	std::string tx_inputs_hash;
	uint32_t out_index = 0;
};

struct ShadowNoteGenerateOutputSeedResponse {
	std::string output_seed;
};

struct ShadowNoteExportViewWalletRequest {};

struct ShadowNoteExportViewWalletResponse {
	std::string audit_key_base_secret_key;
	std::string view_secret_key;
	std::string view_seed;
	std::string view_secrets_signature;
};

struct ShadowNoteSignStartRequest {
	uint32_t version      = 0;
	uint64_t ut           = 0;
	uint32_t inputs_size  = 0;
	uint32_t outputs_size = 0;
	uint32_t extra_size   = 0;
};

struct ShadowNoteEmptyResponse {};

struct ShadowNoteSignAddInputRequest {
	uint64_t amount = 0;
	std::vector<uint32_t> output_indexes;
	std::string output_secret_hash_arg;
	uint32_t address_index = 0;
};

struct ShadowNoteSignAddOutputRequest {
	bool change              = false;
	uint64_t amount          = 0;
	uint32_t dst_address_tag = 0;
	std::string dst_address_S;
	std::string dst_address_Sv;
	uint32_t change_address_index = 0;
};

struct ShadowNoteSignAddOutputResponse {
	std::string public_key;
	std::string encrypted_secret;
	uint32_t encrypted_address_type = 0;
};

struct ShadowNoteSignAddExtraRequest {
	std::string extra_chunk;
};

struct ShadowNoteSignStepARequest {
	std::string output_secret_hash_arg;
	uint64_t address_index = 0;
};

struct ShadowNoteSignStepAResponse {
	std::string sig_p;
	std::string y;
	std::string z;
};

struct ShadowNoteSignStepAMoreDataRequest {
	std::string data_chunk;
};

struct ShadowNoteSignGetC0Request {};

struct ShadowNoteSignGetC0Response {
	std::string c0;
};

struct ShadowNoteSignStepBRequest {
	std::string output_secret_hash_arg;
	uint64_t address_index = 0;
	std::string my_c;
};

struct ShadowNoteSignStepBResponse {
	std::string my_rr;
	std::string rs;
	std::string ra;
	std::string encryption_key;
};

struct ShadowNoteStartProofRequest {
	uint32_t data_size = 0;
};

}}}}  // namespace hw::trezor::messages::shadownote

namespace protobuf {

typedef std::string::const_iterator iterator;

void read(::hw::trezor::messages::shadownote::ShadowNoteEmptyResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteEmptyResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteExportViewWalletRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteExportViewWalletRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteExportViewWalletResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteExportViewWalletResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteGenerateKeyimageRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteGenerateKeyimageRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteGenerateKeyimageResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteGenerateKeyimageResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteGenerateOutputSeedRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteGenerateOutputSeedRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteGenerateOutputSeedResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteGenerateOutputSeedResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteScanOutputsRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteScanOutputsRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteScanOutputsResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteScanOutputsResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignAddExtraRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignAddExtraRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignAddInputRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignAddInputRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignAddOutputRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignAddOutputRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignAddOutputResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignAddOutputResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignGetC0Request &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignGetC0Request &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignGetC0Response &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignGetC0Response &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStartRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStartRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStepAMoreDataRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStepAMoreDataRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStepARequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStepARequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStepAResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStepAResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStepBRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStepBRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteSignStepBResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteSignStepBResponse &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteStartProofRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteStartProofRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteStartRequest &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteStartRequest &v);

void read(::hw::trezor::messages::shadownote::ShadowNoteStartResponse &v, iterator s, iterator e);
std::string write(const ::hw::trezor::messages::shadownote::ShadowNoteStartResponse &v);

}  // namespace protobuf
