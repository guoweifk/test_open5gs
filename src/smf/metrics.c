#include "ogs-app.h"
#include "context.h"

#include "metrics.h"

#include <limits.h>
#include <time.h>

typedef struct smf_metrics_spec_def_s {
    unsigned int type;
    const char *name;
    const char *description;
    int initial_val;
    unsigned int num_labels;
    const char **labels;
} smf_metrics_spec_def_t;

/* Helper generic functions: */
static int smf_metrics_init_inst(ogs_metrics_inst_t **inst, ogs_metrics_spec_t **specs,
        unsigned int len, unsigned int num_labels, const char **labels)
{
    unsigned int i;
    for (i = 0; i < len; i++)
        inst[i] = ogs_metrics_inst_new(specs[i], num_labels, labels);
    return OGS_OK;
}

static int smf_metrics_free_inst(ogs_metrics_inst_t **inst,
        unsigned int len)
{
    unsigned int i;
    for (i = 0; i < len; i++)
        ogs_metrics_inst_free(inst[i]);
    memset(inst, 0, sizeof(inst[0]) * len);
    return OGS_OK;
}

static int smf_metrics_init_spec(ogs_metrics_context_t *ctx,
        ogs_metrics_spec_t **dst, smf_metrics_spec_def_t *src, unsigned int len)
{
    unsigned int i;
    for (i = 0; i < len; i++) {
        dst[i] = ogs_metrics_spec_new(ctx, src[i].type,
                src[i].name, src[i].description,
                src[i].initial_val, src[i].num_labels, src[i].labels,
                NULL);
    }
    return OGS_OK;
}

/* GLOBAL */
ogs_metrics_spec_t *smf_metrics_spec_global[_SMF_METR_GLOB_MAX];
ogs_metrics_inst_t *smf_metrics_inst_global[_SMF_METR_GLOB_MAX];
smf_metrics_spec_def_t smf_metrics_spec_def_global[_SMF_METR_GLOB_MAX] = {
/* Global Counters: */
[SMF_METR_GLOB_CTR_GTP_NEW_NODE_FAILED] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "gtp_new_node_failed",
    .description = "Unable to allocate new GTP (peer) Node",
},
[SMF_METR_GLOB_CTR_GN_RX_PARSE_FAILED] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "gn_rx_parse_failed",
    .description = "Received GTPv1C messages discarded due to parsing failure",
},
[SMF_METR_GLOB_CTR_GN_RX_CREATEPDPCTXREQ] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "gn_rx_createpdpcontextreq",
    .description = "Received GTPv1C CreatePDPContextRequest messages",
},
[SMF_METR_GLOB_CTR_GN_RX_DELETEPDPCTXREQ] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "gn_rx_deletepdpcontextreq",
    .description = "Received GTPv1C DeletePDPContextRequest messages",
},
[SMF_METR_GLOB_CTR_S5C_RX_PARSE_FAILED] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "s5c_rx_parse_failed",
    .description = "Received GTPv2C messages discarded due to parsing failure",
},
[SMF_METR_GLOB_CTR_S5C_RX_CREATESESSIONREQ] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "s5c_rx_createsession",
    .description = "Received GTPv2C CreateSessionRequest messages",
},
[SMF_METR_GLOB_CTR_S5C_RX_DELETESESSIONREQ] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "s5c_rx_deletesession",
    .description = "Received GTPv2C DeleteSessionRequest messages",
},
[SMF_METR_GLOB_CTR_SM_N4SESSIONESTABREQ] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "fivegs_smffunction_sm_n4sessionestabreq",
    .description = "Number of requested N4 session establishments evidented by SMF",
},
[SMF_METR_GLOB_CTR_SM_N4SESSIONREPORT] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "fivegs_smffunction_sm_n4sessionreport",
    .description = "Number of requested N4 session reports evidented by SMF",
},
[SMF_METR_GLOB_CTR_SM_N4SESSIONREPORTSUCC] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "fivegs_smffunction_sm_n4sessionreportsucc",
    .description = "Number of successful N4 session reports evidented by SMF",
},
/* Global Gauges: */
[SMF_METR_GLOB_GAUGE_UES_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "ues_active",
    .description = "Active User Equipments",
},
[SMF_METR_GLOB_GAUGE_BEARERS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "bearers_active",
    .description = "Active Bearers",
},
[SMF_METR_GLOB_GAUGE_GTP1_PDPCTXS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "gtp1_pdpctxs_active",
    .description = "Active GTPv1 PDP Contexts (GGSN)",
},
[SMF_METR_GLOB_GAUGE_GTP2_SESSIONS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "gtp2_sessions_active",
    .description = "Active GTPv2 Sessions (PGW)",
},
[SMF_METR_GLOB_GAUGE_GTP_PEERS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "gtp_peers_active",
    .description = "Active GTP peers",
},
[SMF_METR_GLOB_GAUGE_PFCP_SESSIONS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "pfcp_sessions_active",
    .description = "Active PFCP Sessions",
},
[SMF_METR_GLOB_GAUGE_PFCP_PEERS_ACTIVE] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "pfcp_peers_active",
    .description = "Active PFCP peers",
},
[SMF_METR_GLOB_GAUGE_PROCESS_START_TIME_SECONDS] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "smf_process_start_time_seconds",
    .description = "Unix time when this SMF process started",
},
[SMF_METR_GLOB_GAUGE_EVENT_LOOP_LAG_MILLISECONDS] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "smf_event_loop_lag_milliseconds",
    .description = "Delay of the SMF event-loop watchdog",
},
[SMF_METR_GLOB_GAUGE_EVENT_LOOP_LAG_MAX_MILLISECONDS] = {
    .type = OGS_METRICS_METRIC_TYPE_GAUGE,
    .name = "smf_event_loop_lag_max_milliseconds",
    .description = "Maximum observed delay of the SMF event-loop watchdog",
},
[SMF_METR_GLOB_CTR_EVENT_LOOP_STALL_TOTAL] = {
    .type = OGS_METRICS_METRIC_TYPE_COUNTER,
    .name = "smf_event_loop_stall_total",
    .description = "Watchdog ticks delayed by at least one second",
},
};
int smf_metrics_init_inst_global(void)
{
    return smf_metrics_init_inst(smf_metrics_inst_global, smf_metrics_spec_global,
                _SMF_METR_GLOB_MAX, 0, NULL);
}
int smf_metrics_free_inst_global(void)
{
    return smf_metrics_free_inst(smf_metrics_inst_global, _SMF_METR_GLOB_MAX);
}

/* GTP NODE: */
const char *labels_gtp_node[] = {
    "addr"
};
#define SMF_METR_GTP_NODE_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_gtp_node), \
        .labels = labels_gtp_node, \
    },
ogs_metrics_spec_t *smf_metrics_spec_gtp_node[_SMF_METR_GTP_NODE_MAX];
smf_metrics_spec_def_t smf_metrics_spec_def_gtp_node[_SMF_METR_GTP_NODE_MAX] = {
/* Global Counters: */
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_GN_RX_PARSE_FAILED,
    "gtp_node_gn_rx_parse_failed",
    "Received GTPv1C messages discarded due to parsing failure")
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_GN_RX_CREATEPDPCTXREQ,
    "gtp_node_gn_rx_createpdpcontextreq",
    "Received GTPv1C CreatePDPContextRequest messages")
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_GN_RX_DELETEPDPCTXREQ,
    "gtp_node_gn_rx_deletepdpcontextreq",
    "Received GTPv1C DeletePDPContextRequest messages")
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_S5C_RX_PARSE_FAILED,
    "gtp_node_s5c_rx_parse_failed",
    "Received GTPv2C messages discarded due to parsing failure")
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_S5C_RX_CREATESESSIONREQ,
    "gtp_node_s5c_rx_createsession",
    "Received GTPv2C CreateSessionRequest messages")
SMF_METR_GTP_NODE_CTR_ENTRY(
    SMF_METR_GTP_NODE_CTR_S5C_RX_DELETESESSIONREQ,
    "gtp_node_s5c_rx_deletesession",
    "Received GTPv2C DeleteSessionRequest messages")
};
int smf_metrics_init_inst_gtp_node(ogs_metrics_inst_t **inst, const char *addr)
{
    return smf_metrics_init_inst(inst,
                smf_metrics_spec_gtp_node, _SMF_METR_GTP_NODE_MAX,
                smf_metrics_spec_def_gtp_node->num_labels, (const char *[]){ addr });
}
int smf_metrics_free_inst_gtp_node(ogs_metrics_inst_t **inst)
{
    return smf_metrics_free_inst(inst, _SMF_METR_GTP_NODE_MAX);
}

/* BY SLICE */
const char *labels_slice[] = {
    "plmnid",
    "snssai"
};

#define SMF_METR_BY_SLICE_GAUGE_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_GAUGE, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_slice), \
        .labels = labels_slice, \
    },
#define SMF_METR_BY_SLICE_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_slice), \
        .labels = labels_slice, \
    },
ogs_metrics_spec_t *smf_metrics_spec_by_slice[_SMF_METR_BY_SLICE_MAX];
ogs_hash_t *metrics_hash_by_slice = NULL;   /* hash table for SLICE labels */
smf_metrics_spec_def_t smf_metrics_spec_def_by_slice[_SMF_METR_BY_SLICE_MAX] = {
/* Gauges: */
SMF_METR_BY_SLICE_GAUGE_ENTRY(
    SMF_METR_GAUGE_SM_SESSIONNBR,
    "fivegs_smffunction_sm_sessionnbr",
    "Active Sessions")
SMF_METR_BY_SLICE_CTR_ENTRY(
    SMF_METR_CTR_SM_PDUSESSIONCREATIONREQ,
    "fivegs_smffunction_sm_pdusessioncreationreq",
    "Number of PDU sessions requested to be created by the SMF")
SMF_METR_BY_SLICE_CTR_ENTRY(
    SMF_METR_CTR_SM_PDUSESSIONCREATIONSUCC,
    "fivegs_smffunction_sm_pdusessioncreationsucc",
    "Number of PDU sessions successfully created by the SMF")
};
void smf_metrics_init_by_slice(void);
int smf_metrics_free_inst_by_slice(ogs_metrics_inst_t **inst);
typedef struct smf_metric_key_by_slice_s {
    ogs_plmn_id_t               plmn_id;
    ogs_s_nssai_t               snssai;
    smf_metric_type_by_slice_t  t;
} smf_metric_key_by_slice_t;

void smf_metrics_init_by_slice(void)
{
    metrics_hash_by_slice = ogs_hash_make();
    ogs_assert(metrics_hash_by_slice);
}

void smf_metrics_inst_by_slice_add(ogs_plmn_id_t *plmn,
        ogs_s_nssai_t *snssai, smf_metric_type_by_slice_t t, int val)
{
    ogs_metrics_inst_t *metrics = NULL;
    smf_metric_key_by_slice_t *slice_key;

    slice_key = ogs_calloc(1, sizeof(*slice_key));
    ogs_assert(slice_key);

    if (plmn) {
        slice_key->plmn_id = *plmn;
    }

    if (snssai) {
        slice_key->snssai = *snssai;
    } else {
        slice_key->snssai.sst = 0;
        slice_key->snssai.sd.v = OGS_S_NSSAI_NO_SD_VALUE;
    }

    slice_key->t = t;

    metrics = ogs_hash_get(metrics_hash_by_slice,
            slice_key, sizeof(*slice_key));

    if (!metrics) {
        char plmn_id[OGS_PLMNIDSTRLEN] = "";
        char *s_nssai = NULL;

        if (plmn) {
            ogs_plmn_id_to_string(plmn, plmn_id);
        }

        if (snssai) {
            s_nssai = ogs_sbi_s_nssai_to_string(snssai);
        } else {
            s_nssai = ogs_strdup("");
        }

        metrics = ogs_metrics_inst_new(smf_metrics_spec_by_slice[t],
                smf_metrics_spec_def_by_slice->num_labels,
                (const char *[]){ plmn_id, s_nssai });

        ogs_assert(metrics);
        ogs_hash_set(metrics_hash_by_slice,
                slice_key, sizeof(*slice_key), metrics);

        if (s_nssai)
            ogs_free(s_nssai);
    } else {
        ogs_free(slice_key);
    }

    ogs_metrics_inst_add(metrics, val);
}

int smf_metrics_free_inst_by_slice(ogs_metrics_inst_t **inst)
{
    return smf_metrics_free_inst(inst, _SMF_METR_BY_SLICE_MAX);
}

/* BY SLICE and 5QI */
const char *labels_5qi[] = {
    "plmnid",
    "snssai",
    "fiveqi"
};

#define SMF_METR_BY_5QI_GAUGE_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_GAUGE, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_5qi), \
        .labels = labels_5qi, \
    },
ogs_metrics_spec_t *smf_metrics_spec_by_5qi[_SMF_METR_BY_5QI_MAX];
ogs_hash_t *metrics_hash_by_5qi = NULL;   /* hash table for 5QI label */
smf_metrics_spec_def_t smf_metrics_spec_def_by_5qi[_SMF_METR_BY_5QI_MAX] = {
/* Gauges: */
SMF_METR_BY_5QI_GAUGE_ENTRY(
    SMF_METR_GAUGE_SM_QOSFLOWNBR,
    "fivegs_smffunction_sm_qos_flow_nbr",
    "Number of QoS flows at the SMF")
};
void smf_metrics_init_by_5qi(void);
int smf_metrics_free_inst_by_5qi(ogs_metrics_inst_t **inst);
typedef struct smf_metric_key_by_5qi_s {
    ogs_plmn_id_t               plmn_id;
    ogs_s_nssai_t               snssai;
    uint8_t                     fiveqi;
    smf_metric_type_by_5qi_t    t;
} smf_metric_key_by_5qi_t;

void smf_metrics_init_by_5qi(void)
{
    metrics_hash_by_5qi = ogs_hash_make();
    ogs_assert(metrics_hash_by_5qi);
}
void smf_metrics_inst_by_5qi_add(ogs_plmn_id_t *plmn,
        ogs_s_nssai_t *snssai, uint8_t fiveqi,
        smf_metric_type_by_5qi_t t, int val)
{
    ogs_metrics_inst_t *metrics = NULL;
    smf_metric_key_by_5qi_t *fiveqi_key;

    fiveqi_key = ogs_calloc(1, sizeof(*fiveqi_key));
    ogs_assert(fiveqi_key);

    if (plmn) {
        fiveqi_key->plmn_id = *plmn;
    }

    if (snssai) {
        fiveqi_key->snssai = *snssai;
    } else {
        fiveqi_key->snssai.sst = 0;
        fiveqi_key->snssai.sd.v = OGS_S_NSSAI_NO_SD_VALUE;
    }

    fiveqi_key->fiveqi = fiveqi;
    fiveqi_key->t = t;

    metrics = ogs_hash_get(metrics_hash_by_5qi,
            fiveqi_key, sizeof(*fiveqi_key));

    if (!metrics) {
        char plmn_id[OGS_PLMNIDSTRLEN] = "";
        char *s_nssai = NULL;
        char fiveqi_str[4];

        if (plmn) {
            ogs_plmn_id_to_string(plmn, plmn_id);
        }

        if (snssai) {
            s_nssai = ogs_sbi_s_nssai_to_string(snssai);
        } else {
            s_nssai = ogs_strdup("");
        }

        ogs_snprintf(fiveqi_str, sizeof(fiveqi_str), "%d", fiveqi);

        metrics = ogs_metrics_inst_new(smf_metrics_spec_by_5qi[t],
                smf_metrics_spec_def_by_5qi->num_labels,
                (const char *[]){ plmn_id, s_nssai, fiveqi_str });

        ogs_assert(metrics);
        ogs_hash_set(metrics_hash_by_5qi,
                fiveqi_key, sizeof(*fiveqi_key), metrics);

        if (s_nssai)
            ogs_free(s_nssai);
    } else {
        ogs_free(fiveqi_key);
    }

    ogs_metrics_inst_add(metrics, val);
}

int smf_metrics_free_inst_by_5qi(ogs_metrics_inst_t **inst)
{
    return smf_metrics_free_inst(inst, _SMF_METR_BY_5QI_MAX);
}

/* BY CAUSE */
const char *labels_cause[] = {
    "cause"
};

#define SMF_METR_BY_CAUSE_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_cause), \
        .labels = labels_cause, \
    },
ogs_metrics_spec_t *smf_metrics_spec_by_cause[_SMF_METR_BY_CAUSE_MAX];
ogs_hash_t *metrics_hash_by_cause = NULL;   /* hash table for CAUSE labels */
smf_metrics_spec_def_t smf_metrics_spec_def_by_cause[_SMF_METR_BY_CAUSE_MAX] = {
/* Counters: */
SMF_METR_BY_CAUSE_CTR_ENTRY(
    SMF_METR_CTR_SM_N4SESSIONESTABFAIL,
    "fivegs_smffunction_sm_n4sessionestabfail",
    "Number of failed N4 session establishments evidented by SMF")
SMF_METR_BY_CAUSE_CTR_ENTRY(
    SMF_METR_CTR_SM_PDUSESSIONCREATIONFAIL,
    "fivegs_smffunction_sm_pdusessioncreationfail",
    "Number of PDU sessions failed to be created by the SMF")
};
void smf_metrics_init_by_cause(void);
int smf_metrics_free_inst_by_cause(ogs_metrics_inst_t **inst);
typedef struct smf_metric_key_by_cause_s {
    int                         cause;
    smf_metric_type_by_cause_t  t;
} smf_metric_key_by_cause_t;

void smf_metrics_init_by_cause(void)
{
    metrics_hash_by_cause = ogs_hash_make();
    ogs_assert(metrics_hash_by_cause);
}

void smf_metrics_inst_by_cause_add(int cause,
        smf_metric_type_by_cause_t t, int val)
{
    ogs_metrics_inst_t *metrics = NULL;
    smf_metric_key_by_cause_t *cause_key;

    cause_key = ogs_calloc(1, sizeof(*cause_key));
    ogs_assert(cause_key);

    cause_key->cause = cause;
    cause_key->t = t;

    metrics = ogs_hash_get(metrics_hash_by_cause,
            cause_key, sizeof(*cause_key));

    if (!metrics) {
        char cause_str[4];
        ogs_snprintf(cause_str, sizeof(cause_str), "%d", cause);

        metrics = ogs_metrics_inst_new(smf_metrics_spec_by_cause[t],
                smf_metrics_spec_def_by_cause->num_labels,
                (const char *[]){ cause_str });

        ogs_assert(metrics);
        ogs_hash_set(metrics_hash_by_cause,
                cause_key, sizeof(*cause_key), metrics);
    } else {
        ogs_free(cause_key);
    }

    ogs_metrics_inst_add(metrics, val);
}

int smf_metrics_free_inst_by_cause(ogs_metrics_inst_t **inst)
{
    return smf_metrics_free_inst(inst, _SMF_METR_BY_CAUSE_MAX);
}

/* PFCP RESTORATION / PEER LIVENESS */
typedef enum smf_metric_type_pfcp_node_s {
    SMF_METR_PFCP_NODE_CTR_RESTORATION_RUNS_TOTAL = 0,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_SESSIONS_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_SUCCESS_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_REJECT_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_TIMEOUT_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_LOCAL_ERROR_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_COMPLETED_RUNS_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_OVERLAP_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_INTERRUPTED_SESSIONS_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_LATE_RESULT_TOTAL,
    SMF_METR_PFCP_NODE_CTR_RESTORATION_DEASSOCIATED_ACTIVE_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_TX_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_RX_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_RX_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_ACTIVE_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_TOTAL,
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_ACTIVE_TOTAL,
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_ATTEMPT_TOTAL,
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_RETRY_TOTAL,
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_SUCCESS_TOTAL,
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_DEASSOCIATED_TOTAL,
    SMF_METR_PFCP_NODE_GAUGE_ASSOCIATED,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_BATCH_SIZE,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_PENDING,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_ACTIVE,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_SUCCESS_CURRENT,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_REJECT_CURRENT,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_TIMEOUT_CURRENT,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LOCAL_ERROR_CURRENT,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LAST_DURATION_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_DISPATCH_DURATION_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_MAX_RETRIES,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_T1_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_DEADLINE_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_GENERATION,
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING,
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_MAX_RTT_MILLISECONDS,
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_ACTIVE_MILLISECONDS,
    _SMF_METR_PFCP_NODE_MAX,
} smf_metric_type_pfcp_node_t;

typedef enum smf_metric_type_pfcp_attempt_s {
    SMF_METR_PFCP_ATTEMPT_CTR_TX_PACKETS_TOTAL = 0,
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_PACKETS_CURRENT,
    SMF_METR_PFCP_ATTEMPT_CTR_TX_BYTES_TOTAL,
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_BYTES_CURRENT,
    SMF_METR_PFCP_ATTEMPT_CTR_TX_ERRORS_TOTAL,
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_ERRORS_CURRENT,
    SMF_METR_PFCP_ATTEMPT_CTR_SUCCESS_TOTAL,
    SMF_METR_PFCP_ATTEMPT_GAUGE_SUCCESS_CURRENT,
    SMF_METR_PFCP_ATTEMPT_CTR_REJECT_TOTAL,
    SMF_METR_PFCP_ATTEMPT_GAUGE_REJECT_CURRENT,
    SMF_METR_PFCP_ATTEMPT_CTR_TIMEOUT_TOTAL,
    SMF_METR_PFCP_ATTEMPT_GAUGE_TIMEOUT_CURRENT,
    _SMF_METR_PFCP_ATTEMPT_MAX,
} smf_metric_type_pfcp_attempt_t;

typedef enum smf_metric_type_pfcp_cause_s {
    SMF_METR_PFCP_CAUSE_CTR_REJECT_TOTAL = 0,
    SMF_METR_PFCP_CAUSE_GAUGE_REJECT_CURRENT,
    _SMF_METR_PFCP_CAUSE_MAX,
} smf_metric_type_pfcp_cause_t;

static const char *labels_pfcp_node[] = {
    "upf"
};
static const char *labels_pfcp_attempt[] = {
    "upf",
    "attempt"
};
static const char *labels_pfcp_cause[] = {
    "upf",
    "cause"
};

#define SMF_METR_PFCP_NODE_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_node), \
        .labels = labels_pfcp_node, \
    },
#define SMF_METR_PFCP_NODE_GAUGE_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_GAUGE, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_node), \
        .labels = labels_pfcp_node, \
    },
#define SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_attempt), \
        .labels = labels_pfcp_attempt, \
    },
#define SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_GAUGE, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_attempt), \
        .labels = labels_pfcp_attempt, \
    },
#define SMF_METR_PFCP_CAUSE_CTR_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_COUNTER, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_cause), \
        .labels = labels_pfcp_cause, \
    },
#define SMF_METR_PFCP_CAUSE_GAUGE_ENTRY(_id, _name, _desc) \
    [_id] = { \
        .type = OGS_METRICS_METRIC_TYPE_GAUGE, \
        .name = _name, \
        .description = _desc, \
        .num_labels = OGS_ARRAY_SIZE(labels_pfcp_cause), \
        .labels = labels_pfcp_cause, \
    },

static ogs_metrics_spec_t *
    smf_metrics_spec_pfcp_node[_SMF_METR_PFCP_NODE_MAX];
static ogs_metrics_spec_t *
    smf_metrics_spec_pfcp_attempt[_SMF_METR_PFCP_ATTEMPT_MAX];
static ogs_metrics_spec_t *
    smf_metrics_spec_pfcp_cause[_SMF_METR_PFCP_CAUSE_MAX];

static smf_metrics_spec_def_t
smf_metrics_spec_def_pfcp_node[_SMF_METR_PFCP_NODE_MAX] = {
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_RUNS_TOTAL,
    "pfcp_restoration_runs_total",
    "Number of PFCP restoration batches started")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_SESSIONS_TOTAL,
    "pfcp_restoration_sessions_total",
    "Number of sessions included in PFCP restoration batches")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_SUCCESS_TOTAL,
    "pfcp_restoration_success_total",
    "Number of PFCP session restorations accepted")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_REJECT_TOTAL,
    "pfcp_restoration_reject_total",
    "Number of PFCP session restorations explicitly rejected")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_TIMEOUT_TOTAL,
    "pfcp_restoration_timeout_total",
    "Number of PFCP session restorations that exhausted all attempts")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_LOCAL_ERROR_TOTAL,
    "pfcp_restoration_local_error_total",
    "Number of PFCP session restorations not started due to a local error")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_COMPLETED_RUNS_TOTAL,
    "pfcp_restoration_completed_runs_total",
    "Number of PFCP restoration batches that reached zero pending sessions")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_OVERLAP_TOTAL,
    "pfcp_restoration_overlap_total",
    "Restoration batches started before the previous batch completed")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_INTERRUPTED_SESSIONS_TOTAL,
    "pfcp_restoration_interrupted_sessions_total",
    "Sessions still pending when a newer restoration batch started")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_LATE_RESULT_TOTAL,
    "pfcp_restoration_late_result_total",
    "Terminal results belonging to an older restoration generation")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_RESTORATION_DEASSOCIATED_ACTIVE_TOTAL,
    "pfcp_restoration_deassociated_while_active_total",
    "PFCP de-associations observed while restoration had pending sessions")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_TX_TOTAL,
    "pfcp_heartbeat_transactions_started_total",
    "PFCP heartbeat transactions started by the SMF; retransmissions are not included")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_RX_TOTAL,
    "pfcp_heartbeat_request_rx_total",
    "PFCP Heartbeat Requests received by the SMF")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_RX_TOTAL,
    "pfcp_heartbeat_response_rx_total",
    "PFCP Heartbeat Responses received by the SMF")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_ACTIVE_TOTAL,
    "pfcp_heartbeat_response_while_restoration_active_total",
    "PFCP Heartbeat Responses received while restoration had pending sessions")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_TOTAL,
    "pfcp_heartbeat_timeout_total",
    "PFCP heartbeat transactions that exhausted all attempts")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_ACTIVE_TOTAL,
    "pfcp_heartbeat_timeout_while_restoration_active_total",
    "PFCP heartbeat timeouts while restoration had pending sessions")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_ATTEMPT_TOTAL,
    "pfcp_association_attempt_total",
    "PFCP Association Setup attempts started by the SMF")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_RETRY_TOTAL,
    "pfcp_association_retry_total",
    "PFCP Association retry timer expirations")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_SUCCESS_TOTAL,
    "pfcp_association_success_total",
    "Transitions to the associated PFCP state")
SMF_METR_PFCP_NODE_CTR_ENTRY(
    SMF_METR_PFCP_NODE_CTR_ASSOCIATION_DEASSOCIATED_TOTAL,
    "pfcp_association_deassociated_total",
    "Transitions out of the associated PFCP state")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_ASSOCIATED,
    "pfcp_peer_associated",
    "Whether this PFCP peer is currently in the associated state")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_BATCH_SIZE,
    "pfcp_restoration_batch_size",
    "Number of sessions in the current or most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_PENDING,
    "pfcp_restoration_pending",
    "Sessions in the current restoration batch without a terminal result")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_ACTIVE,
    "pfcp_restoration_active",
    "Whether a PFCP restoration batch currently has pending sessions")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_SUCCESS_CURRENT,
    "pfcp_restoration_success_current",
    "Accepted sessions in the current or most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_REJECT_CURRENT,
    "pfcp_restoration_reject_current",
    "Rejected sessions in the current or most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_TIMEOUT_CURRENT,
    "pfcp_restoration_timeout_current",
    "Timed-out sessions in the current or most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LOCAL_ERROR_CURRENT,
    "pfcp_restoration_local_error_current",
    "Locally failed sessions in the current or most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LAST_DURATION_MILLISECONDS,
    "pfcp_restoration_last_duration_milliseconds",
    "Duration of the most recently completed restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_DISPATCH_DURATION_MILLISECONDS,
    "pfcp_restoration_dispatch_duration_milliseconds",
    "Time spent synchronously dispatching the most recent restoration batch")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_MAX_RETRIES,
    "pfcp_restoration_configured_max_retries",
    "Configured retransmissions after the first restoration request")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_T1_MILLISECONDS,
    "pfcp_restoration_configured_t1_milliseconds",
    "Configured PFCP T1 for restoration requests")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_DEADLINE_MILLISECONDS,
    "pfcp_restoration_configured_deadline_milliseconds",
    "Configured maximum restoration transaction duration")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_GENERATION,
    "pfcp_restoration_generation",
    "Monotonic restoration generation within the SMF process")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING,
    "pfcp_heartbeat_outstanding",
    "Whether the SMF is waiting for a PFCP Heartbeat Response")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_MILLISECONDS,
    "pfcp_heartbeat_last_rtt_milliseconds",
    "Elapsed time from the latest PFCP Heartbeat Request to its Response")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_MAX_RTT_MILLISECONDS,
    "pfcp_heartbeat_max_rtt_milliseconds",
    "Maximum PFCP Heartbeat transaction latency observed by this SMF process")
SMF_METR_PFCP_NODE_GAUGE_ENTRY(
    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_ACTIVE_MILLISECONDS,
    "pfcp_heartbeat_last_rtt_while_restoration_active_milliseconds",
    "Latest PFCP Heartbeat latency observed while restoration had pending sessions")
};

static smf_metrics_spec_def_t
smf_metrics_spec_def_pfcp_attempt[_SMF_METR_PFCP_ATTEMPT_MAX] = {
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_TX_PACKETS_TOTAL,
    "pfcp_restoration_tx_packets_total",
    "Restoration request packets sent in this attempt window")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_PACKETS_CURRENT,
    "pfcp_restoration_tx_packets_current",
    "Restoration request packets sent in this attempt for the current batch")
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_TX_BYTES_TOTAL,
    "pfcp_restoration_tx_bytes_total",
    "Restoration request bytes sent in this attempt window")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_BYTES_CURRENT,
    "pfcp_restoration_tx_bytes_current",
    "Restoration request bytes sent in this attempt for the current batch")
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_TX_ERRORS_TOTAL,
    "pfcp_restoration_tx_errors_total",
    "Local send errors for restoration packets in this attempt window")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_ERRORS_CURRENT,
    "pfcp_restoration_tx_errors_current",
    "Local send errors in this attempt for the current restoration batch")
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_SUCCESS_TOTAL,
    "pfcp_restoration_success_by_attempt_total",
    "Accepted restoration transactions by response attempt window")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_SUCCESS_CURRENT,
    "pfcp_restoration_success_by_attempt_current",
    "Accepted restoration transactions by attempt in the current batch")
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_REJECT_TOTAL,
    "pfcp_restoration_reject_by_attempt_total",
    "Rejected restoration transactions by response attempt window")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_REJECT_CURRENT,
    "pfcp_restoration_reject_by_attempt_current",
    "Rejected restoration transactions by attempt in the current batch")
SMF_METR_PFCP_ATTEMPT_CTR_ENTRY(
    SMF_METR_PFCP_ATTEMPT_CTR_TIMEOUT_TOTAL,
    "pfcp_restoration_timeout_by_attempt_total",
    "Restoration timeouts by final transmission attempt")
SMF_METR_PFCP_ATTEMPT_GAUGE_ENTRY(
    SMF_METR_PFCP_ATTEMPT_GAUGE_TIMEOUT_CURRENT,
    "pfcp_restoration_timeout_by_attempt_current",
    "Restoration timeouts by final attempt in the current batch")
};

static smf_metrics_spec_def_t
smf_metrics_spec_def_pfcp_cause[_SMF_METR_PFCP_CAUSE_MAX] = {
SMF_METR_PFCP_CAUSE_CTR_ENTRY(
    SMF_METR_PFCP_CAUSE_CTR_REJECT_TOTAL,
    "pfcp_restoration_reject_by_cause_total",
    "Rejected restoration transactions by PFCP cause")
SMF_METR_PFCP_CAUSE_GAUGE_ENTRY(
    SMF_METR_PFCP_CAUSE_GAUGE_REJECT_CURRENT,
    "pfcp_restoration_reject_by_cause_current",
    "Rejected restoration transactions by cause in the current batch")
};

typedef struct smf_pfcp_restoration_attempt_metrics_s {
    ogs_metrics_inst_t *inst[_SMF_METR_PFCP_ATTEMPT_MAX];
} smf_pfcp_restoration_attempt_metrics_t;

typedef struct smf_pfcp_restoration_cause_metrics_s {
    ogs_metrics_inst_t *inst[_SMF_METR_PFCP_CAUSE_MAX];
} smf_pfcp_restoration_cause_metrics_t;

typedef struct smf_pfcp_restoration_metrics_s {
    ogs_pfcp_node_t *node;
    char upf[OGS_ADDRSTRLEN];

    uint64_t generation;
    uint64_t started_msec;
    int pending;
    bool active;

    uint64_t heartbeat_started_msec;
    uint64_t heartbeat_max_rtt_msec;

    ogs_metrics_inst_t *node_inst[_SMF_METR_PFCP_NODE_MAX];
    smf_pfcp_restoration_attempt_metrics_t attempt[UINT8_MAX + 1];
    smf_pfcp_restoration_cause_metrics_t cause[UINT8_MAX + 1];
} smf_pfcp_restoration_metrics_t;

static ogs_hash_t *metrics_hash_pfcp_restoration = NULL;
static ogs_timer_t *event_loop_watchdog = NULL;
static uint64_t event_loop_watchdog_expected_msec = 0;
static uint64_t event_loop_watchdog_max_lag_msec = 0;

#define SMF_EVENT_LOOP_WATCHDOG_INTERVAL_MSEC 1000
#define SMF_EVENT_LOOP_STALL_THRESHOLD_MSEC 1000

static uint64_t monotonic_msec(void)
{
    ogs_time_t now = ogs_get_monotonic_time();

    if (now <= 0)
        return 0;

    return (uint64_t)ogs_time_to_msec(now);
}

static int metric_int_from_u64(uint64_t value)
{
    return value > INT_MAX ? INT_MAX : (int)value;
}

static void metric_inst_set_u64(ogs_metrics_inst_t *inst, uint64_t value)
{
    ogs_assert(inst);
    ogs_metrics_inst_set(inst, metric_int_from_u64(value));
}

static smf_pfcp_restoration_metrics_t *
smf_metrics_pfcp_state_get(ogs_pfcp_node_t *node, bool create)
{
    smf_pfcp_restoration_metrics_t *state = NULL;

    ogs_assert(node);

    if (!metrics_hash_pfcp_restoration)
        return NULL;

    state = ogs_hash_get(
            metrics_hash_pfcp_restoration, &node, sizeof(node));
    if (!state && create) {
        int i;
        const char *addr;

        state = ogs_calloc(1, sizeof(*state));
        ogs_assert(state);
        state->node = node;

        addr = ogs_sockaddr_to_string_static(node->addr_list);
        ogs_cpystrn(state->upf, addr ? addr : "unknown", sizeof(state->upf));

        for (i = 0; i < _SMF_METR_PFCP_NODE_MAX; i++) {
            state->node_inst[i] = ogs_metrics_inst_new(
                    smf_metrics_spec_pfcp_node[i],
                    OGS_ARRAY_SIZE(labels_pfcp_node),
                    (const char *[]){ state->upf });
            ogs_assert(state->node_inst[i]);
        }

        ogs_metrics_inst_set(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_MAX_RETRIES],
                smf_self()->pfcp_restoration.max_retries);
        metric_inst_set_u64(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_T1_MILLISECONDS],
                smf_self()->pfcp_restoration.t1_msec);
        metric_inst_set_u64(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_DEADLINE_MILLISECONDS],
                (smf_self()->pfcp_restoration.max_retries + 1ULL) *
                    smf_self()->pfcp_restoration.t1_msec);

        ogs_hash_set(metrics_hash_pfcp_restoration,
                &state->node, sizeof(state->node), state);
    }

    return state;
}

static smf_pfcp_restoration_attempt_metrics_t *
smf_metrics_pfcp_attempt_get(
        smf_pfcp_restoration_metrics_t *state, uint8_t attempt)
{
    smf_pfcp_restoration_attempt_metrics_t *metrics;

    ogs_assert(state);
    ogs_assert(attempt > 0);

    metrics = &state->attempt[attempt];
    if (!metrics->inst[0]) {
        int i;
        char attempt_string[4];

        ogs_snprintf(attempt_string, sizeof(attempt_string), "%u", attempt);
        for (i = 0; i < _SMF_METR_PFCP_ATTEMPT_MAX; i++) {
            metrics->inst[i] = ogs_metrics_inst_new(
                    smf_metrics_spec_pfcp_attempt[i],
                    OGS_ARRAY_SIZE(labels_pfcp_attempt),
                    (const char *[]){ state->upf, attempt_string });
            ogs_assert(metrics->inst[i]);
        }
    }

    return metrics;
}

static smf_pfcp_restoration_cause_metrics_t *
smf_metrics_pfcp_cause_get(
        smf_pfcp_restoration_metrics_t *state, uint8_t cause)
{
    smf_pfcp_restoration_cause_metrics_t *metrics;

    ogs_assert(state);

    metrics = &state->cause[cause];
    if (!metrics->inst[0]) {
        int i;
        char cause_string[4];

        ogs_snprintf(cause_string, sizeof(cause_string), "%u", cause);
        for (i = 0; i < _SMF_METR_PFCP_CAUSE_MAX; i++) {
            metrics->inst[i] = ogs_metrics_inst_new(
                    smf_metrics_spec_pfcp_cause[i],
                    OGS_ARRAY_SIZE(labels_pfcp_cause),
                    (const char *[]){ state->upf, cause_string });
            ogs_assert(metrics->inst[i]);
        }
    }

    return metrics;
}

static void smf_metrics_pfcp_complete_if_done(
        smf_pfcp_restoration_metrics_t *state)
{
    uint64_t now;

    ogs_assert(state);

    if (!state->active || state->pending != 0)
        return;

    state->active = false;
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_ACTIVE], 0);
    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_COMPLETED_RUNS_TOTAL]);

    now = monotonic_msec();
    if (now >= state->started_msec) {
        metric_inst_set_u64(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LAST_DURATION_MILLISECONDS],
                now - state->started_msec);
    }
}

static bool smf_metrics_pfcp_terminal_matches(
        smf_pfcp_restoration_metrics_t *state, uint64_t generation)
{
    ogs_assert(state);

    if (state->active && state->generation == generation)
        return true;

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_LATE_RESULT_TOTAL]);
    return false;
}

static void smf_metrics_pfcp_terminal(
        smf_pfcp_restoration_metrics_t *state, uint64_t generation)
{
    ogs_assert(state);

    if (!smf_metrics_pfcp_terminal_matches(state, generation))
        return;

    if (state->pending > 0)
        state->pending--;

    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_PENDING],
            state->pending);

    smf_metrics_pfcp_complete_if_done(state);
}

uint64_t smf_metrics_pfcp_restoration_begin(
        ogs_pfcp_node_t *node, int total_sessions,
        uint8_t max_retries, uint32_t t1_msec)
{
    int i;
    uint64_t deadline;
    smf_pfcp_restoration_metrics_t *state;

    ogs_assert(node);
    ogs_assert(total_sessions >= 0);
    ogs_assert(max_retries < UINT8_MAX);
    ogs_assert(t1_msec > 0);

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    if (state->active && state->pending > 0) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_CTR_RESTORATION_OVERLAP_TOTAL]);
        ogs_metrics_inst_add(
                state->node_inst[
                    SMF_METR_PFCP_NODE_CTR_RESTORATION_INTERRUPTED_SESSIONS_TOTAL],
                state->pending);
    }

    state->generation++;
    state->started_msec = monotonic_msec();
    state->pending = total_sessions;
    state->active = total_sessions > 0;

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_RUNS_TOTAL]);
    ogs_metrics_inst_add(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_SESSIONS_TOTAL],
            total_sessions);

    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_BATCH_SIZE],
            total_sessions);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_PENDING],
            total_sessions);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_ACTIVE],
            state->active ? 1 : 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_SUCCESS_CURRENT], 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_REJECT_CURRENT], 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_TIMEOUT_CURRENT], 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LOCAL_ERROR_CURRENT], 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_DISPATCH_DURATION_MILLISECONDS],
            0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_MAX_RETRIES],
            max_retries);
    metric_inst_set_u64(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_T1_MILLISECONDS],
            t1_msec);
    deadline = (max_retries + 1ULL) * t1_msec;
    metric_inst_set_u64(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_CONFIGURED_DEADLINE_MILLISECONDS],
            deadline);
    metric_inst_set_u64(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_RESTORATION_GENERATION],
            state->generation);

    for (i = 1; i <= UINT8_MAX; i++) {
        smf_pfcp_restoration_attempt_metrics_t *attempt_metrics =
            &state->attempt[i];

        if (attempt_metrics->inst[0]) {
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_TX_PACKETS_CURRENT], 0);
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_TX_BYTES_CURRENT], 0);
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_TX_ERRORS_CURRENT], 0);
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_SUCCESS_CURRENT], 0);
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_REJECT_CURRENT], 0);
            ogs_metrics_inst_set(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_TIMEOUT_CURRENT], 0);
        }

        if (state->cause[i].inst[0]) {
            ogs_metrics_inst_set(
                    state->cause[i].inst[
                        SMF_METR_PFCP_CAUSE_GAUGE_REJECT_CURRENT], 0);
        }
    }
    if (state->cause[0].inst[0]) {
        ogs_metrics_inst_set(
                state->cause[0].inst[
                    SMF_METR_PFCP_CAUSE_GAUGE_REJECT_CURRENT], 0);
    }

    smf_metrics_pfcp_complete_if_done(state);

    return state->generation;
}

uint64_t smf_metrics_pfcp_restoration_current_generation(
        ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, false);
    return state ? state->generation : 0;
}

void smf_metrics_pfcp_restoration_dispatch_complete(
        ogs_pfcp_node_t *node, uint64_t generation)
{
    uint64_t now;
    smf_pfcp_restoration_metrics_t *state;

    ogs_assert(node);

    state = smf_metrics_pfcp_state_get(node, false);
    if (!state || state->generation != generation)
        return;

    now = monotonic_msec();
    if (now >= state->started_msec) {
        metric_inst_set_u64(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_DISPATCH_DURATION_MILLISECONDS],
                now - state->started_msec);
    }
}

void smf_metrics_pfcp_restoration_tx(
        ogs_pfcp_xact_t *xact, uint8_t attempt, int result)
{
    int bytes = 0;
    smf_pfcp_restoration_metrics_t *state;
    smf_pfcp_restoration_attempt_metrics_t *attempt_metrics;

    ogs_assert(xact);
    ogs_assert(xact->node);
    ogs_assert(attempt > 0);

    state = smf_metrics_pfcp_state_get(xact->node, true);
    ogs_assert(state);
    attempt_metrics = smf_metrics_pfcp_attempt_get(state, attempt);

    if (xact->step > 0 && xact->seq[xact->step - 1].pkbuf)
        bytes = (int)xact->seq[xact->step - 1].pkbuf->len;

    ogs_metrics_inst_inc(
            attempt_metrics->inst[
                SMF_METR_PFCP_ATTEMPT_CTR_TX_PACKETS_TOTAL]);
    ogs_metrics_inst_add(
            attempt_metrics->inst[
                SMF_METR_PFCP_ATTEMPT_CTR_TX_BYTES_TOTAL], bytes);

    if (state->active &&
        state->generation == xact->restoration_generation) {
        ogs_metrics_inst_inc(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_PACKETS_CURRENT]);
        ogs_metrics_inst_add(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_GAUGE_TX_BYTES_CURRENT], bytes);
    }

    if (result != OGS_OK) {
        ogs_metrics_inst_inc(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_CTR_TX_ERRORS_TOTAL]);
        if (state->active &&
            state->generation == xact->restoration_generation) {
            ogs_metrics_inst_inc(
                    attempt_metrics->inst[
                        SMF_METR_PFCP_ATTEMPT_GAUGE_TX_ERRORS_CURRENT]);
        }
    }
}

void smf_metrics_pfcp_restoration_success(ogs_pfcp_xact_t *xact)
{
    smf_pfcp_restoration_metrics_t *state;
    smf_pfcp_restoration_attempt_metrics_t *attempt_metrics;

    ogs_assert(xact);
    ogs_assert(xact->node);

    state = smf_metrics_pfcp_state_get(xact->node, true);
    ogs_assert(state);
    attempt_metrics = smf_metrics_pfcp_attempt_get(
            state, xact->response_attempt);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_SUCCESS_TOTAL]);
    ogs_metrics_inst_inc(
            attempt_metrics->inst[
                SMF_METR_PFCP_ATTEMPT_CTR_SUCCESS_TOTAL]);

    if (state->active &&
        state->generation == xact->restoration_generation) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_SUCCESS_CURRENT]);
        ogs_metrics_inst_inc(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_GAUGE_SUCCESS_CURRENT]);
    }

    smf_metrics_pfcp_terminal(state, xact->restoration_generation);
}

void smf_metrics_pfcp_restoration_reject(
        ogs_pfcp_xact_t *xact, uint8_t cause)
{
    smf_pfcp_restoration_metrics_t *state;
    smf_pfcp_restoration_attempt_metrics_t *attempt_metrics;
    smf_pfcp_restoration_cause_metrics_t *cause_metrics;

    ogs_assert(xact);
    ogs_assert(xact->node);

    state = smf_metrics_pfcp_state_get(xact->node, true);
    ogs_assert(state);
    attempt_metrics = smf_metrics_pfcp_attempt_get(
            state, xact->response_attempt);
    cause_metrics = smf_metrics_pfcp_cause_get(state, cause);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_REJECT_TOTAL]);
    ogs_metrics_inst_inc(
            attempt_metrics->inst[
                SMF_METR_PFCP_ATTEMPT_CTR_REJECT_TOTAL]);
    ogs_metrics_inst_inc(
            cause_metrics->inst[
                SMF_METR_PFCP_CAUSE_CTR_REJECT_TOTAL]);

    if (state->active &&
        state->generation == xact->restoration_generation) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_REJECT_CURRENT]);
        ogs_metrics_inst_inc(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_GAUGE_REJECT_CURRENT]);
        ogs_metrics_inst_inc(
                cause_metrics->inst[
                    SMF_METR_PFCP_CAUSE_GAUGE_REJECT_CURRENT]);
    }

    smf_metrics_pfcp_terminal(state, xact->restoration_generation);
}

void smf_metrics_pfcp_restoration_timeout(ogs_pfcp_xact_t *xact)
{
    smf_pfcp_restoration_metrics_t *state;
    smf_pfcp_restoration_attempt_metrics_t *attempt_metrics;

    ogs_assert(xact);
    ogs_assert(xact->node);

    state = smf_metrics_pfcp_state_get(xact->node, true);
    ogs_assert(state);
    attempt_metrics = smf_metrics_pfcp_attempt_get(
            state, xact->response_attempt);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_TIMEOUT_TOTAL]);
    ogs_metrics_inst_inc(
            attempt_metrics->inst[
                SMF_METR_PFCP_ATTEMPT_CTR_TIMEOUT_TOTAL]);

    if (state->active &&
        state->generation == xact->restoration_generation) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_TIMEOUT_CURRENT]);
        ogs_metrics_inst_inc(
                attempt_metrics->inst[
                    SMF_METR_PFCP_ATTEMPT_GAUGE_TIMEOUT_CURRENT]);
    }

    smf_metrics_pfcp_terminal(state, xact->restoration_generation);
}

void smf_metrics_pfcp_restoration_local_error(
        ogs_pfcp_node_t *node, uint64_t generation)
{
    smf_pfcp_restoration_metrics_t *state;

    ogs_assert(node);

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_RESTORATION_LOCAL_ERROR_TOTAL]);
    if (state->active && state->generation == generation) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_RESTORATION_LOCAL_ERROR_CURRENT]);
    }

    smf_metrics_pfcp_terminal(state, generation);
}

void smf_metrics_pfcp_restoration_deassociated(ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    if (state->active && state->pending > 0) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_CTR_RESTORATION_DEASSOCIATED_ACTIVE_TOTAL]);
    }
}

#define SMF_METRICS_PFCP_NODE_INC(_node, _metric) \
    do { \
        smf_pfcp_restoration_metrics_t *state = \
            smf_metrics_pfcp_state_get((_node), true); \
        ogs_assert(state); \
        ogs_metrics_inst_inc(state->node_inst[(_metric)]); \
    } while (0)

void smf_metrics_pfcp_heartbeat_request_tx(ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_TX_TOTAL]);
    state->heartbeat_started_msec = monotonic_msec();
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING], 1);
}

void smf_metrics_pfcp_heartbeat_request_rx(ogs_pfcp_node_t *node)
{
    SMF_METRICS_PFCP_NODE_INC(
            node, SMF_METR_PFCP_NODE_CTR_HEARTBEAT_REQUEST_RX_TOTAL);
}

void smf_metrics_pfcp_heartbeat_response_rx(ogs_pfcp_node_t *node)
{
    uint64_t now, rtt = 0;
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_RX_TOTAL]);

    now = monotonic_msec();
    if (state->heartbeat_started_msec > 0 &&
        now >= state->heartbeat_started_msec) {
        rtt = now - state->heartbeat_started_msec;
        metric_inst_set_u64(
                state->node_inst[
                    SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_MILLISECONDS],
                rtt);
        if (rtt > state->heartbeat_max_rtt_msec) {
            state->heartbeat_max_rtt_msec = rtt;
            metric_inst_set_u64(
                    state->node_inst[
                        SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_MAX_RTT_MILLISECONDS],
                    state->heartbeat_max_rtt_msec);
        }

        if (state->active && state->pending > 0) {
            ogs_metrics_inst_inc(
                    state->node_inst[
                        SMF_METR_PFCP_NODE_CTR_HEARTBEAT_RESPONSE_ACTIVE_TOTAL]);
            metric_inst_set_u64(
                    state->node_inst[
                        SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_LAST_RTT_ACTIVE_MILLISECONDS],
                    rtt);
        }
    }

    state->heartbeat_started_msec = 0;
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING], 0);
}

void smf_metrics_pfcp_heartbeat_timeout(ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_TOTAL]);
    state->heartbeat_started_msec = 0;
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING], 0);
    if (state->active && state->pending > 0) {
        ogs_metrics_inst_inc(
                state->node_inst[
                    SMF_METR_PFCP_NODE_CTR_HEARTBEAT_TIMEOUT_ACTIVE_TOTAL]);
    }
}

void smf_metrics_pfcp_association_attempt(ogs_pfcp_node_t *node)
{
    SMF_METRICS_PFCP_NODE_INC(
            node, SMF_METR_PFCP_NODE_CTR_ASSOCIATION_ATTEMPT_TOTAL);
}

void smf_metrics_pfcp_association_retry(ogs_pfcp_node_t *node)
{
    SMF_METRICS_PFCP_NODE_INC(
            node, SMF_METR_PFCP_NODE_CTR_ASSOCIATION_RETRY_TOTAL);
}

void smf_metrics_pfcp_association_success(ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_ASSOCIATION_SUCCESS_TOTAL]);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_ASSOCIATED], 1);
}

void smf_metrics_pfcp_association_deassociated(ogs_pfcp_node_t *node)
{
    smf_pfcp_restoration_metrics_t *state;

    state = smf_metrics_pfcp_state_get(node, true);
    ogs_assert(state);

    ogs_metrics_inst_inc(
            state->node_inst[
                SMF_METR_PFCP_NODE_CTR_ASSOCIATION_DEASSOCIATED_TOTAL]);
    state->heartbeat_started_msec = 0;
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_ASSOCIATED], 0);
    ogs_metrics_inst_set(
            state->node_inst[
                SMF_METR_PFCP_NODE_GAUGE_HEARTBEAT_OUTSTANDING], 0);
}

static void smf_metrics_event_loop_watchdog(void *data)
{
    uint64_t now, lag = 0;

    (void)data;

    now = monotonic_msec();
    if (now > event_loop_watchdog_expected_msec)
        lag = now - event_loop_watchdog_expected_msec;

    metric_inst_set_u64(
            smf_metrics_inst_global[
                SMF_METR_GLOB_GAUGE_EVENT_LOOP_LAG_MILLISECONDS], lag);

    if (lag > event_loop_watchdog_max_lag_msec) {
        event_loop_watchdog_max_lag_msec = lag;
        metric_inst_set_u64(
                smf_metrics_inst_global[
                    SMF_METR_GLOB_GAUGE_EVENT_LOOP_LAG_MAX_MILLISECONDS],
                event_loop_watchdog_max_lag_msec);
    }

    if (lag >= SMF_EVENT_LOOP_STALL_THRESHOLD_MSEC) {
        smf_metrics_inst_global_inc(
                SMF_METR_GLOB_CTR_EVENT_LOOP_STALL_TOTAL);
    }

    event_loop_watchdog_expected_msec =
        now + SMF_EVENT_LOOP_WATCHDOG_INTERVAL_MSEC;
    if (event_loop_watchdog) {
        ogs_timer_start(event_loop_watchdog,
                ogs_time_from_msec(SMF_EVENT_LOOP_WATCHDOG_INTERVAL_MSEC));
    }
}

int smf_metrics_event_loop_watchdog_start(void)
{
    if (event_loop_watchdog)
        return OGS_OK;

    event_loop_watchdog = ogs_timer_add(
            ogs_app()->timer_mgr, smf_metrics_event_loop_watchdog, NULL);
    if (!event_loop_watchdog) {
        ogs_error("Cannot create SMF event-loop watchdog timer");
        return OGS_ERROR;
    }

    event_loop_watchdog_max_lag_msec = 0;
    event_loop_watchdog_expected_msec =
        monotonic_msec() + SMF_EVENT_LOOP_WATCHDOG_INTERVAL_MSEC;
    ogs_timer_start(event_loop_watchdog,
            ogs_time_from_msec(SMF_EVENT_LOOP_WATCHDOG_INTERVAL_MSEC));

    return OGS_OK;
}

void smf_metrics_event_loop_watchdog_stop(void)
{
    if (!event_loop_watchdog)
        return;

    ogs_timer_stop(event_loop_watchdog);
    ogs_timer_delete(event_loop_watchdog);
    event_loop_watchdog = NULL;
}

void smf_metrics_init(void)
{
    ogs_metrics_context_t *ctx = ogs_metrics_self();
    ogs_metrics_context_init();

    smf_metrics_init_spec(ctx, smf_metrics_spec_global, smf_metrics_spec_def_global,
            _SMF_METR_GLOB_MAX);

    smf_metrics_init_spec(ctx, smf_metrics_spec_gtp_node, smf_metrics_spec_def_gtp_node,
            _SMF_METR_GTP_NODE_MAX);

    smf_metrics_init_spec(ctx, smf_metrics_spec_by_slice,
            smf_metrics_spec_def_by_slice, _SMF_METR_BY_SLICE_MAX);
    smf_metrics_init_spec(ctx, smf_metrics_spec_by_5qi,
            smf_metrics_spec_def_by_5qi, _SMF_METR_BY_5QI_MAX);
    smf_metrics_init_spec(ctx, smf_metrics_spec_by_cause,
            smf_metrics_spec_def_by_cause, _SMF_METR_BY_CAUSE_MAX);
    smf_metrics_init_spec(ctx, smf_metrics_spec_pfcp_node,
            smf_metrics_spec_def_pfcp_node, _SMF_METR_PFCP_NODE_MAX);
    smf_metrics_init_spec(ctx, smf_metrics_spec_pfcp_attempt,
            smf_metrics_spec_def_pfcp_attempt, _SMF_METR_PFCP_ATTEMPT_MAX);
    smf_metrics_init_spec(ctx, smf_metrics_spec_pfcp_cause,
            smf_metrics_spec_def_pfcp_cause, _SMF_METR_PFCP_CAUSE_MAX);

    smf_metrics_init_inst_global();
    metric_inst_set_u64(
            smf_metrics_inst_global[
                SMF_METR_GLOB_GAUGE_PROCESS_START_TIME_SECONDS],
            (uint64_t)time(NULL));
    smf_metrics_init_by_slice();
    smf_metrics_init_by_5qi();
    smf_metrics_init_by_cause();

    metrics_hash_pfcp_restoration = ogs_hash_make();
    ogs_assert(metrics_hash_pfcp_restoration);
}

void smf_metrics_final(void)
{
    ogs_hash_index_t *hi;

    smf_metrics_event_loop_watchdog_stop();

    if (metrics_hash_pfcp_restoration) {
        for (hi = ogs_hash_first(metrics_hash_pfcp_restoration);
             hi; hi = ogs_hash_next(hi)) {
            smf_pfcp_restoration_metrics_t *state =
                (smf_pfcp_restoration_metrics_t *)ogs_hash_this_val(hi);

            ogs_assert(state);
            ogs_hash_set(metrics_hash_pfcp_restoration,
                    &state->node, sizeof(state->node), NULL);
            ogs_free(state);
        }
        ogs_hash_destroy(metrics_hash_pfcp_restoration);
        metrics_hash_pfcp_restoration = NULL;
    }

    if (metrics_hash_by_slice) {
        for (hi = ogs_hash_first(metrics_hash_by_slice); hi; hi = ogs_hash_next(hi)) {
            smf_metric_key_by_slice_t *key =
                (smf_metric_key_by_slice_t *)ogs_hash_this_key(hi);
            //void *val = ogs_hash_this_val(hi);

            ogs_hash_set(metrics_hash_by_slice, key, sizeof(*key), NULL);

            ogs_free(key);
            /* don't free val (metric itself) -
             * it will be free'd by ogs_metrics_context_final() */
            //ogs_free(val);
        }
        ogs_hash_destroy(metrics_hash_by_slice);
    }
    if (metrics_hash_by_5qi) {
        for (hi = ogs_hash_first(metrics_hash_by_5qi); hi; hi = ogs_hash_next(hi)) {
            smf_metric_key_by_5qi_t *key =
                (smf_metric_key_by_5qi_t *)ogs_hash_this_key(hi);
            //void *val = ogs_hash_this_val(hi);

            ogs_hash_set(metrics_hash_by_5qi, key, sizeof(*key), NULL);

            ogs_free(key);
            /* don't free val (metric itself) -
             * it will be free'd by ogs_metrics_context_final() */
            //ogs_free(val);
        }
        ogs_hash_destroy(metrics_hash_by_5qi);
    }
    if (metrics_hash_by_cause) {
        for (hi = ogs_hash_first(metrics_hash_by_cause); hi; hi = ogs_hash_next(hi)) {
            smf_metric_key_by_cause_t *key =
                (smf_metric_key_by_cause_t *)ogs_hash_this_key(hi);
            //void *val = ogs_hash_this_val(hi);

            ogs_hash_set(metrics_hash_by_cause, key, sizeof(*key), NULL);

            ogs_free(key);
            /* don't free val (metric itself) -
             * it will be free'd by ogs_metrics_context_final() */
            //ogs_free(val);
        }
        ogs_hash_destroy(metrics_hash_by_cause);
    }

    ogs_metrics_context_final();
}
