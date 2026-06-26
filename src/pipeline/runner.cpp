#include "sat/pipeline/runner.hpp"

#include "sat/pipeline/calibrator.hpp"
#include "sat/pipeline/correlator.hpp"
#include "sat/pipeline/segmenter.hpp"
#include "sat/pipeline/balancer.hpp"
#include "sat/pipeline/normalizer.hpp"
#include "sat/pipeline/reconciler.hpp"
#include "sat/pipeline/projector.hpp"
#include "sat/pipeline/resolver.hpp"
#include "sat/pipeline/sampler.hpp"
#include "sat/pipeline/ledger.hpp"
#include "sat/pipeline/scanner.hpp"
#include "sat/pipeline/window_model.hpp"
#include "sat/pipeline/retention.hpp"
#include "sat/pipeline/classifier.hpp"
#include "sat/pipeline/packer.hpp"
#include "sat/pipeline/verifier.hpp"
#include "sat/pipeline/stitcher.hpp"
#include "sat/pipeline/auditor.hpp"
#include "sat/pipeline/forecaster.hpp"
#include "sat/pipeline/synchronizer.hpp"
#include "sat/pipeline/throttler.hpp"
#include "sat/pipeline/mapper.hpp"
#include "sat/pipeline/planner.hpp"
#include "sat/pipeline/router.hpp"
#include "sat/pipeline/qualifier.hpp"
#include "sat/pipeline/indexer.hpp"
#include "sat/pipeline/expander.hpp"
#include "sat/pipeline/compressor.hpp"
#include "sat/pipeline/allocator.hpp"
#include "sat/pipeline/summarizer.hpp"
#include "sat/pipeline/sequencer.hpp"
#include "sat/pipeline/profiler.hpp"
#include "sat/pipeline/partitioner.hpp"
#include "sat/pipeline/deduplicator.hpp"
#include "sat/pipeline/hydrator.hpp"
#include "sat/pipeline/dispatcher.hpp"
#include "sat/pipeline/observer.hpp"
#include "sat/pipeline/gatekeeper.hpp"
#include "sat/pipeline/bookkeeper.hpp"
#include "sat/pipeline/curator.hpp"
#include "sat/pipeline/scheduler.hpp"
#include "sat/pipeline/condenser.hpp"
#include "sat/pipeline/interpolator.hpp"
#include "sat/pipeline/extractor.hpp"
#include "sat/pipeline/annotator.hpp"
#include "sat/pipeline/enricher.hpp"
#include "sat/pipeline/pruner.hpp"
#include "sat/pipeline/sentinel.hpp"
#include "sat/pipeline/state.hpp"

namespace sat {
namespace pipeline {

uint32_t RunAnalysisPipeline(const Catalog& catalog,
                             const std::vector<TimelineBucket>& buckets) {
  StageState state = BuildInitialState(catalog, buckets);
  RunCalibrator(state);
  RunCorrelator(state);
  RunSegmenter(state);
  RunBalancer(state);
  RunNormalizer(state);
  RunReconciler(state);
  RunProjector(state);
  RunResolver(state);
  RunSampler(state);
  RunLedger(state);
  RunScanner(state);
  RunWindowModel(state);
  RunRetention(state);
  RunClassifier(state);
  RunPacker(state);
  RunVerifier(state);
  RunStitcher(state);
  RunAuditor(state);
  RunForecaster(state);
  RunSynchronizer(state);
  RunThrottler(state);
  RunMapper(state);
  RunPlanner(state);
  RunRouter(state);
  RunQualifier(state);
  RunIndexer(state);
  RunExpander(state);
  RunCompressor(state);
  RunAllocator(state);
  RunSummarizer(state);
  RunSequencer(state);
  RunProfiler(state);
  RunPartitioner(state);
  RunDeduplicator(state);
  RunHydrator(state);
  RunDispatcher(state);
  RunObserver(state);
  RunGatekeeper(state);
  RunBookkeeper(state);
  RunCurator(state);
  RunScheduler(state);
  RunCondenser(state);
  RunInterpolator(state);
  RunExtractor(state);
  RunAnnotator(state);
  RunEnricher(state);
  RunPruner(state);
  RunSentinel(state);
  return FoldState(state);
}

}  // namespace pipeline
}  // namespace sat
