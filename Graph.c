#include <assert.h>
#include <complex.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void swap_unsigned(unsigned *a, unsigned *b);
unsigned unsignedMinimum(unsigned a, unsigned b);
unsigned unsignedMaximum(unsigned a, unsigned b);

bool **allocateFalseMatrix(unsigned m, unsigned n);
void freeBooleanMatrix(bool **matrix, unsigned m);

void jacobi_eigenvalues(unsigned n, double A[n][n], double eigenvalues[n]);
void qr_real_eigenvalues(unsigned n, const double A[n][n], double evals[n]);
void qr_eigenvalues(unsigned n, double complex A[n][n], double complex evals[n]);
void freeMatrix(double **matrix, unsigned m);
double calculateEuclideanNorm(double *a, unsigned n);
double **allocate_zero_matrix(unsigned m, unsigned n);

typedef struct Edge {
  unsigned destination;
  double weight;
  struct Edge *next;
} Edge;

typedef struct {
  unsigned size;
  Edge **edges;
} Graph;

bool is_valid(const Graph *g);
bool isEmpty(const Graph *g);
bool isTrivial(const Graph *g);
bool isEdgeless(const Graph *g);
bool isRegular(const Graph *g);
bool isComplete(const Graph *g);
bool hasSelfLoops(const Graph *g);
bool isBalanced(const Graph *g);
bool isEulerianUndirected(const Graph *g);
bool isEulerianDirected(const Graph *g);
bool isWeaklyConnected(const Graph *g);
bool isStronglyConnected(const Graph *g);
bool isBipartite(const Graph *g);
bool isUndirected(const Graph *g);
bool has_parallel_edges(const Graph *g);
bool isDirectedForest(const Graph *g);
bool isUndirectedForest(const Graph *g);
bool is_directed_tree(const Graph *g);
bool isUndirectedTree(const Graph *g);
bool is_directed_path_graph(const Graph *g);
bool is_undirected_path_graph(const Graph *g);
bool isCycleGraph(const Graph *g);
bool isStarGraph(const Graph *g);
bool isWheelGraph(const Graph *g);
bool hasIsolatedVertices(const Graph *g);
bool isTournament(const Graph *g);
bool hasNegativeWeights(const Graph *g);
bool isCubic(const Graph *g);
bool hasDirectedCycle(const Graph *g);
bool hasUndirectedCycle(const Graph *g);
bool hasNegativeCycle(const Graph *g);
bool is_self_complementary(const Graph *g);
bool isChordal(const Graph *g);
bool isPerfect(const Graph *g);
bool isPlanar(const Graph *g);
bool isOuterplanar(const Graph *g);
bool isSelfCentered(const Graph *g);
bool isDistanceRegular(const Graph *g);
bool hasHamiltonianPathSufficientCondition(const Graph *g);
bool is_permutation_graph(const Graph *g);
bool is_interval_graph(const Graph *g);
bool has_sources(const Graph *g);
bool has_sinks(const Graph *g);
bool is_panconnected(const Graph *g);
bool isKRegular(const Graph *g, unsigned k);
bool is_k_connected(const Graph *g, unsigned k);
bool is_proper_coloring(const Graph *g, const unsigned *coloring);
bool is_proper_edge_coloring(const Graph *g, const unsigned *coloring);
bool hasConstantWeights(const Graph *g, double x);
bool isDense(const Graph *g, double threshold);
bool isIsolated(const Graph *g, unsigned v);
bool is_source(const Graph *g, unsigned v);
bool is_sink(const Graph *g, unsigned v);
bool isUniversalSource(const Graph *g, unsigned v);
bool isUniversalSink(const Graph *g, unsigned v);
bool isDirectedLeaf(const Graph *g, unsigned v);
bool is_undirected_leaf(const Graph *g, unsigned v);
bool canReachAll(const Graph *g, unsigned v);
bool isArticulationVertex(const Graph *g, unsigned v);
bool isSimplicial(const Graph *g, unsigned v);
bool isCactus(const Graph *g);
bool has_directed_edge(const Graph *g, unsigned u, unsigned v);
bool has_undirected_edge(const Graph *g, unsigned u, unsigned v);
bool hasPath(const Graph *g, unsigned u, unsigned v);
bool have_common_neighbors(const Graph *g, unsigned u, unsigned v);
bool isDirectedBridge(const Graph *g, unsigned u, unsigned v);
bool is_undirected_bridge(const Graph *g, unsigned u, unsigned v);
bool has_weighted_directed_edge(const Graph *g, unsigned u, unsigned v, double weight);
bool hasWeightedUndirectedEdge(const Graph *g, unsigned u, unsigned v, double weight);
bool isTriangle(const Graph *g, unsigned u, unsigned v, unsigned w);
bool is_clique(const Graph *g, const bool *set);
bool is_maximal_clique(const Graph *g, const bool *set);
bool is_maximum_clique(const Graph *g, const bool *set);
bool isIndependentSet(const Graph *g, const bool *set);
bool isVertexCover(const Graph *g, const bool *set);
bool is_dominating_set(const Graph *g, const bool *set);
bool is_total_dominating_set(const Graph *g, const bool *set);
bool is_connected_subset(const Graph *g, const bool *set);
bool is_subgraph_cyclic(const Graph *g, const bool *set);
bool is_dominated_vertex(const Graph *g, const bool *set, unsigned v);
bool is_totally_dominated_vertex(const Graph *g, const bool *set, unsigned v);
bool is_clique_extension(const Graph *g, const bool *set, unsigned v);
bool is_roman_dominating_set(const Graph *g, const char *set);
bool is_roman_dominated_vertex(const Graph *g, const char *set, unsigned v);
bool isTopologicalSort(const Graph *g, const unsigned *ordering);
bool is_maximal_matching(const Graph *g, const unsigned *matching);
bool is_perfect_matching(const Graph *g, const unsigned *matching);
bool is_automorphism(const Graph *g, const unsigned *mapping);
bool is_self_complement(const Graph *g, const unsigned *mapping);
bool isWalk(const Graph *g, const unsigned *sequence, unsigned length);
bool isPath(const Graph *g, const unsigned *sequence, unsigned length);
bool isHamiltonianPath(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedTrail(const Graph *g, const unsigned *sequence, unsigned length);
bool isUndirectedTrail(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedEulerianPath(const Graph *g, const unsigned *sequence, unsigned length);
bool isUndirectedEulerianPath(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedCycle(const Graph *g, const unsigned *sequence, unsigned length);
bool is_simple_directed_cycle(const Graph *g, const unsigned *sequence, unsigned length);
bool is_simple_undirected_cycle(const Graph *g, const unsigned *sequence, unsigned length);
bool isHamiltonianCycle(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length);
bool isUndirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length);
bool is_fractional_vertex_cover(const Graph *g, double *cover);
bool isSubGraph(const Graph *g1, const Graph *g2);
bool isSpanningDirectedTree(const Graph *g1, const Graph *g2);
bool is_spanning_undirected_tree(const Graph *g1, const Graph *g2);
bool isIsomorphic(const Graph *g1, const Graph *g2);
bool is_isomorphism(const Graph *g1, const Graph *g2, const unsigned *mapping);

bool *graphCenter(const Graph *g);
bool *graphPeriphery(const Graph *g);
bool *findArticulationPoints(const Graph *g);
bool *find_maximum_clique(const Graph *g);
bool *findApproximatedMaximumClique(const Graph *g);
bool *getIsolatedVertices(const Graph *g);
bool *getSources(const Graph *g);
bool *getSinks(const Graph *g);
bool *findMinimumVertexCover(const Graph *g);
bool *findApproximatedMinimumVertexCover(const Graph *g);
bool *getSelfLoops(const Graph *g);
bool *findMaximalIndependentSet(const Graph *g);
bool *findMaximumIndependentSet(const Graph *g);
bool *find_feedback_vertex_set(const Graph *g);
bool *findVertexCut(const Graph *g);
bool *find_minimum_dominating_set(const Graph *g);
bool *find_total_dominating_set(const Graph *g);
bool *find_connected_dominating_set(const Graph *g);
bool *findCriticalNodesAttack(const Graph *g, unsigned k);
bool *getInNeighbors(const Graph *g, unsigned v);
bool *getOutNeighbors(const Graph *g, unsigned v);
bool *getVerticesReachableFrom(const Graph *g, unsigned v);
bool *getVerticesThatCanReach(const Graph *g, unsigned v);
bool *getCommonNeighbors(const Graph *g, unsigned u, unsigned v);
bool *getLocalVertexCut(const Graph *g, unsigned u, unsigned v);

bool **createAdjacencyMatrix(const Graph *g);
bool **findEdgeCut(const Graph *g);
bool **findLocalEdgeCut(const Graph *g, unsigned u, unsigned v);

char *find_roman_dominating_set(const Graph *g);
char *graph_to_string(const Graph *g);
char *graph_to_canonical_string(const Graph *g);
char *mapped_graph_to_string(const Graph *g, const unsigned *map);

Graph *string_to_graph(const char *string);
Graph *create_graph(unsigned n);
Graph *create_directed_path(unsigned n);
Graph *create_undirected_path(unsigned n);
Graph *createCycle(unsigned n);
Graph *createStar(unsigned n);
Graph *createWheel(unsigned n);
Graph *createComplete(unsigned n);
Graph *createRandom(unsigned n, double p, bool directed, bool weighted);
Graph *copy_graph(const Graph *g);
Graph *createTranspose(const Graph *g);
Graph *createUnweighted(const Graph *g);
Graph *createUndirected(const Graph *g);
Graph *createComplement(const Graph *g);
Graph *createDirectedLine(const Graph *g);
Graph *createUndirectedLine(const Graph *g);
Graph *createUnderlying(const Graph *g);
Graph *get_minimum_spanning_tree_by_kruskal(const Graph *g);
Graph *get_minimum_spanning_tree_by_prim(const Graph *g);
Graph *create_directed_barycentric_subdivision(const Graph *g);
Graph *create_undirected_barycentric_subdivision(const Graph *g);
Graph *createTransitiveClosure(const Graph *g);
Graph *findFeedbackArcSet(const Graph *g);
Graph *find_undirected_unweighted_feedback_edge_set(const Graph *g);
Graph *createCactusGraph(const Graph *g);
Graph *createDualGraph(const Graph *g);
Graph *createBipartiteDoubleCover(const Graph *g);
Graph *createStronglyConnectedComponentsQuotient(const Graph *g);
Graph *createDualHypergraphProjection(const Graph *g);
Graph *create_clique_graph(const Graph *g);
Graph *create_gomory_hu_tree(const Graph *g);
Graph *create_tree_decomposition(const Graph *g);
Graph *createPower(const Graph *g, unsigned k);
Graph *createVertexSubgraph(const Graph *g, const bool *set);
Graph *createEdgeSubgraph(const Graph *g, const bool *set);
Graph *createUnion(const Graph *g1, const Graph *g2);
Graph *createDisjointUnion(const Graph *g1, const Graph *g2);
Graph *create_cartesian_product(const Graph *g1, const Graph *g2);
Graph *createTensorProduct(const Graph *g1, const Graph *g2);
Graph *createLexicographicalProduct(const Graph *g1, const Graph *g2);
Graph *createStrongProduct(const Graph *g1, const Graph *g2);
Graph *createRootedProduct(const Graph *g1, const Graph *g2);
Graph *create_modular_product(const Graph *g1, const Graph *g2);

void destroy_graph(Graph *g);
void addVertex(Graph *g);
void deleteSelfLoops(Graph *g);
void deleteInvalidEdges(Graph *g);
void printGraph(const Graph *g);
void deleteDirectedEdgeByIndex(Graph *g, unsigned i);
void deleteOutgoingEdges(Graph *g, unsigned v);
void deleteIncomingEdges(Graph *g, unsigned v);
void deleteVertex(Graph *g, unsigned v);
void add_directed_edge(Graph *g, unsigned u, unsigned v);
void add_undirected_edge(Graph *g, unsigned u, unsigned v);
void delete_first_directed_edge(Graph *g, unsigned u, unsigned v);
void delete_first_undirected_edge(Graph *g, unsigned u, unsigned v);
void delete_matching_directed_edges(Graph *g, unsigned u, unsigned v);
void delete_matching_undirected_edges(Graph *g, unsigned u, unsigned v);
void transfer_outgoing_edges(Graph *g, unsigned u, unsigned v);
void transfer_incoming_edges(Graph *g, unsigned u, unsigned v);
void transfer_undirected_edges(Graph *g, unsigned u, unsigned v);
void contract_vertices(Graph *g, unsigned u, unsigned v);
void subdivideEdge(Graph *g, unsigned u, unsigned v);
void add_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight);
void add_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_first_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_first_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_matching_weighted_directed_edges(Graph *g, unsigned u, unsigned v, double weight);
void delete_matching_weighted_undirected_edges(Graph *g, unsigned u, unsigned v, double weight);

unsigned getSize(const Graph *g);
unsigned count_directed_edges(const Graph *g);
unsigned count_undirected_edges(const Graph *g);
unsigned countSelfLoops(const Graph *g);
unsigned countTriangles(const Graph *g);
unsigned count_sources(const Graph *g);
unsigned count_sinks(const Graph *g);
unsigned countSourceLeaves(const Graph *g);
unsigned countSinkLeaves(const Graph *g);
unsigned countUndirectedLeaves(const Graph *g);
unsigned countParallelEdges(const Graph *g);
unsigned countIsolatedVertices(const Graph *g);
unsigned countStronglyConnectedComponents(const Graph *g);
unsigned count_components(const Graph *g);
unsigned calculate_maximum_component_size(const Graph *g);
unsigned getFirstActiveVertex(const Graph *g);
unsigned calculate_wiener_index(const Graph *g);
unsigned calculate_wiener_polarity_index(const Graph *g);
unsigned calculate_hosoya_index(const Graph *g);
unsigned countInvalidEdges(const Graph *g);
unsigned calculateDirectedUnweightedGirth(const Graph *g);
unsigned calculateUndirectedUnweightedGirth(const Graph *g);
unsigned calculateUnweightedRadius(const Graph *g);
unsigned calculateUnweightedDiameter(const Graph *g);
unsigned calculateMinimumVertexCut(const Graph *g);
unsigned countSpanningTrees(const Graph *g);
unsigned calculate_chromatic_number(const Graph *g);
unsigned calculate_clique_number(const Graph *g);
unsigned calculateTreewidth(const Graph *g);
unsigned calculateDirectedEdgeConnectivity(const Graph *g);
unsigned calculateDegeneracy(const Graph *g);
unsigned calculate_vertex_connectivity(const Graph *g);
unsigned calculateEdgeConnectivity(const Graph *g);
unsigned count_automorphisms(const Graph *g);
unsigned calculateVertexFrustrationNumber(const Graph *g);
unsigned calculateEdgeFrustrationNumber(const Graph *g);
unsigned calculate_independence_number(const Graph *g);
unsigned calculateDominatingNumber(const Graph *g);
unsigned calculateVertexCoverNumber(const Graph *g);
unsigned calculate_pathwidth(const Graph *g);
unsigned calculateCliqueWidth(const Graph *g);
unsigned calculate_carving_width(const Graph *g);
unsigned calculate_cutwidth(const Graph *g);
unsigned calculate_feedback_vertex_set_number(const Graph *g);
unsigned calculate_feedback_arc_set_number(const Graph *g);
unsigned find_source(const Graph *g);
unsigned find_sink(const Graph *g);
unsigned calculate_graph_integrity(const Graph *g);
unsigned calculate_cycle_rank(const Graph *g);
unsigned countSelfLoopsAtVertex(const Graph *g, unsigned v);
unsigned get_out_degree(const Graph *g, unsigned v);
unsigned getInDegree(const Graph *g, unsigned v);
unsigned getDegree(const Graph *g, unsigned v);
unsigned calculateUnweightedEccentricity(const Graph *g, unsigned v);
unsigned countSimpleCyclesThroughVertex(const Graph *g, unsigned v);
unsigned count_in_neighbors(const Graph *g, unsigned v);
unsigned count_out_neighbors(const Graph *g, unsigned v);
unsigned count_neighbors(const Graph *g, unsigned v);
unsigned calculate_vertex_h_index(const Graph *g, unsigned v);
unsigned get_neighbor(const Graph *g, unsigned v, unsigned i);
unsigned getNeighborhoodSize(const Graph *g, unsigned v, unsigned k);
unsigned countCommonNeighbors(const Graph *g, unsigned u, unsigned v);
unsigned countShortestPaths(const Graph *g, unsigned u, unsigned v);
unsigned calculate_unweighted_distance(const Graph *g, unsigned u, unsigned v);
unsigned count_matching_edges(const Graph *g, unsigned u, unsigned v);
unsigned calculate_local_vertex_connectivity(const Graph *g, unsigned u, unsigned v);
unsigned calculateLocalEdgeConnectivity(const Graph *g, unsigned u, unsigned v);
unsigned countWalks(const Graph *g, unsigned u, unsigned v);
unsigned countPaths(const Graph *g, unsigned u, unsigned v);
unsigned countDirectedTrails(const Graph *g, unsigned u, unsigned v);
unsigned countUndirectedTrails(const Graph *g, unsigned u, unsigned v);
unsigned countSimpleCyclesThroughEdge(const Graph *g, unsigned u, unsigned v);
unsigned count_matching_weighted_edges(const Graph *g, unsigned u, unsigned v, double weight);
unsigned get_unweighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e);
unsigned get_weighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e);
unsigned get_subset_size(const Graph *g, const bool *set);
unsigned get_first_vertex_in_subset(const Graph *g, const bool *set);
unsigned calculate_cut_size(const Graph *g, const bool *set);
unsigned count_subgraph_components(const Graph *g, const bool *set);
unsigned calculate_subgraph_maximum_component_size(const Graph *g, const bool *set);
unsigned calculateBandwidth(const Graph *g, const unsigned *ordering);
unsigned calculate_layout_pathwidth(const Graph *g, const unsigned *ordering);

unsigned *getInDegrees(const Graph *g);
unsigned *getOutDegrees(const Graph *g);
unsigned *getDegrees(const Graph *g);
unsigned *getInDegreeDistribution(const Graph *g);
unsigned *getOutDegreeDistribution(const Graph *g);
unsigned *findGreedyVertexColoring(const Graph *g);
unsigned *find_optimal_vertex_coloring(const Graph *g);
unsigned *findWelchPowellGraphColoring(const Graph *g);
unsigned *find_greedy_edge_coloring(const Graph *g);
unsigned *find_optimal_edge_coloring(const Graph *g);
unsigned *getStronglyConnectedComponents(const Graph *g);
unsigned *getTopologicalSort(const Graph *g);
unsigned *findMaximumBipartiteMatching(const Graph *g);
unsigned *findMaximumUnweightedMatching(const Graph *g);
unsigned *findMaximumWeightedMatching(const Graph *g);
unsigned *findMinimumEdgeCover(const Graph *g);
unsigned *findApproximatedMinimumEdgeCover(const Graph *g);
unsigned *calculateCoreDecomposition(const Graph *g);
unsigned *findCommunities(const Graph *g);
unsigned *findKTrusses(const Graph *g);
unsigned *findDegeneracyOrdering(const Graph *g);
unsigned *calculate_clique_peeling(const Graph *g);
unsigned *calculate_unweighted_eccentricity_distribution(const Graph *g);
unsigned *find_k_cores_distribution(const Graph *g);
unsigned *calculateUnweightedDistances(const Graph *g, unsigned v);
unsigned *getPreOrderSort(const Graph *g, unsigned v);
unsigned *getPostOrderSort(const Graph *g, unsigned v);
unsigned *getBreadthFirstSort(const Graph *g, unsigned v);
unsigned *calculate_graphlet_degree_vector(const Graph *g, unsigned v);
unsigned *findChinesePostmanTour(const Graph *g, unsigned *length);
unsigned *findEulerianPathOrCircuit(const Graph *g, unsigned *length);
unsigned *get_shortest_path(const Graph *g, unsigned u, unsigned v);
unsigned *find_isomorphic_mapping(const Graph *g1, const Graph *g2);

unsigned **getAllPairsUnweightedDistances(const Graph *g);
unsigned **getBridges(const Graph *g);
unsigned **get_automorphism_group_generators(const Graph *g, unsigned *count);

double getMinimumWeight(const Graph *g);
double getMaximumWeight(const Graph *g);
double sumWeights(const Graph *g);
double calculateWeightedRadius(const Graph *g);
double calculateWeightedDiameter(const Graph *g);
double calculate_density(const Graph *g);
double calculateAverageClusteringCoefficient(const Graph *g);
double calculate_directed_weighted_girth(const Graph *g);
double calculateUndirectedWeightedGirth(const Graph *g);
double calculateFordFulkersonMinCut(const Graph *g);
double calculateStoerWagnerMinCut(const Graph *g);
double calculateBruteForceMinCut(const Graph *g);
double calculateMinCut(const Graph *g);
double calculate_graph_energy(const Graph *g);
double calculateAssortativityCoefficient(const Graph *g);
double calculate_algebraic_connectivity(const Graph *g);
double calculate_global_efficiency(const Graph *g);
double calculateEffectiveGraphResistance(const Graph *g);
double calculateRandicIndex(const Graph *g);
double calculateZagrebIndex(const Graph *g);
double calculateSecondZagrebIndex(const Graph *g);
double calculateNaturalConnectivity(const Graph *g);
double calculatePercolationThreshold(const Graph *g);
double calculateCorePeripheralScore(const Graph *g);
double calculateSymmetryRatio(const Graph *g);
double calculate_vulnerability_index(const Graph *g);
double calculate_graph_tenacity(const Graph *g);
double calculate_scattering_number(const Graph *g);
double calculate_estrada_index(const Graph *g);
double calculate_balaban_j_index(const Graph *g);
double calculate_von_neumann_entropy(const Graph *g);
double calculateWeightedEccentricity(const Graph *g, unsigned v);
double getNormalizedInDegree(const Graph *g, unsigned v);
double getNormalizedOutDegree(const Graph *g, unsigned v);
double calculateLocalClusteringCoefficient(const Graph *g, unsigned v);
double sum_in_weights(const Graph *g, unsigned v);
double sum_out_weights(const Graph *g, unsigned v);
double calculate_vertex_flow_vitality(const Graph *g, unsigned v);
double calculate_burts_constraint(const Graph *g, unsigned v);
double calculate_local_efficiency(const Graph *g, unsigned v);
double get_weight(const Graph *g, unsigned u, unsigned v);
double calculate_weighted_distance(const Graph *g, unsigned u, unsigned v);
double calculateEdmondsKarpMaximumFlow(const Graph *g, unsigned u, unsigned v);
double calculate_direct_investment(const Graph *g, unsigned u, unsigned v);
double calculate_indirect_investment(const Graph *g, unsigned u, unsigned v);
double calculate_hitting_time(const Graph *g, unsigned u, unsigned v);
double calculate_commute_time(const Graph *g, unsigned u, unsigned v);
double calculate_cosine_similarity(const Graph *g, unsigned u, unsigned v);
double calculateSubgraphDensity(const Graph *g, const bool *set);
double calculateConductance(const Graph *g, const bool *set);
double calculateNormalizedCut(const Graph *g, const bool *set);
double calculate_subgraph_efficiency(const Graph *g, const bool *set);
double calculateModularity(const Graph *g, const unsigned *partition);
double calculatePathWeight(const Graph *g, const unsigned *path, unsigned length);

double *calculate_degree_centrality(const Graph *g);
double *calculateClosenessCentrality(const Graph *g);
double *calculateBetweennessCentrality(const Graph *g);
double *calculateHarmonicCentrality(const Graph *g);
double *calculateSubgraphCentrality(const Graph *g);
double *calculateLoadCentrality(const Graph *g);
double *calculate_information_centrality(const Graph *g);
double *calculate_eigenvector_centrality(const Graph *g);
double *calculate_random_walk_betweenness_centrality(const Graph *g);
double *calculate_coreness_centrality(const Graph *g);
double *calculate_pagerank_centrality(const Graph *g);
double *calculate_normalized_laplacian_spectrum(const Graph *g);
double *calculate_distance_laplacian_spectrum(const Graph *g);
double *calculate_signless_laplacian_spectrum(const Graph *g);
double *find_minimum_fractional_vertex_cover_by_backtracking(const Graph *g);
double *find_minimum_fractional_vertex_cover_by_bipartite_matching(const Graph *g);
double *calculateBellmanFord(const Graph *g, unsigned v);
double *calculateWeightedDistances(const Graph *g, unsigned v);

double (*calculateGraphLayout(const Graph *g, unsigned iterations))[2];

double **create_distance_matrix_by_floyd_warshall(const Graph *g);
double **calculateJaccardCoefficientMatrix(const Graph *g);
double **calculateAdamicAdarIndex(const Graph *g);
double **calculate_preferential_attachment(const Graph *g);
double **calculateOllivierRicciCurvature(const Graph *g);
double **calculate_forman_ricci_curvature(const Graph *g);
double **calculate_resource_allocation_index(const Graph *g);
double **create_directed_normalized_laplacian_matrix(const Graph *g);
double **create_undirected_normalized_laplacian_matrix(const Graph *g);
double **create_seidel_adjacency_matrix(const Graph *g);
double **calculate_cosine_similarity_matrix(const Graph *g);
double **calculate_lewis_weights(const Graph *g);

double complex *calculate_adjacency_spectrum(const Graph *g);
double complex *calculate_ihara_zeta_function_poles(const Graph *g, unsigned *count);

int main();



void swap_unsigned(unsigned *a, unsigned *b) {
  if (!a || !b) return;
  unsigned t = *a;
  *a = *b;
  *b = t;
}

unsigned unsignedMinimum(unsigned a, unsigned b) {
  return a <= b ? a : b;
}

unsigned unsignedMaximum(unsigned a, unsigned b) {
  return a >= b ? a : b;
}



[[nodiscard]] bool **allocateFalseMatrix(unsigned m, unsigned n) {
  bool **matrix = malloc(m * sizeof(bool *));
  if (!matrix) return nullptr;
  for (unsigned i = 0; i < m; i++) {
    matrix[i] = calloc(n, sizeof(bool));
    if (!matrix[i]) {
      for (unsigned j = 0; j < i; j++) free(matrix[j]);
      free(matrix);
      return nullptr;
    }
  }
  return matrix;
}

void freeBooleanMatrix(bool **matrix, unsigned m) {
  if (!matrix) return;
  for (unsigned i = 0; i < m; i++) free(matrix[i]);
  free(matrix);
}



void jacobi_eigenvalues(unsigned n, double A[n][n], double evals[n]) {
  if (n > 0 && (!A || !evals)) return;
  for (unsigned iter = 0; iter < 5000; iter++) {
    unsigned p = 0, q = 1;
    double max_val = 0;
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = i + 1; j < n; j++)
        if (fabs(A[i][j]) > max_val) {
          max_val = fabs(A[i][j]);
          p = i;
          q = j;
        }
    if (max_val < 1e-12) break;
    double phi = 0.5 * atan2(2 * A[p][q], A[q][q] - A[p][p]);
    double c = cos(phi), s = sin(phi);
    double app = A[p][p], aqq = A[q][q], apq = A[p][q];
    A[p][p] = c * c * app - 2 * s * c * apq + s * s * aqq;
    A[q][q] = s * s * app + 2 * s * c * apq + c * c * aqq;
    A[p][q] = A[q][p] = 0;
    for (unsigned r = 0; r < n; r++)
      if (r != p && r != q) {
        double arp = c * A[r][p] - s * A[r][q];
        double arq = s * A[r][p] + c * A[r][q];
        A[r][p] = A[p][r] = arp;
        A[r][q] = A[q][r] = arq;
      }
  }
  for (unsigned i = 0; i < n; i++) evals[i] = A[i][i];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = i + 1; j < n; j++)
      if (evals[j] < evals[i]) {
        double t = evals[i];
        evals[i] = evals[j];
        evals[j] = t;
      }
}

static void qr_step(unsigned m, unsigned n, double complex A[n][n], double complex shift) {
  double complex Q[m][m] = {}, R[m][m] = {};
  for (unsigned i = 0; i < m; i++) {
    A[i][i] -= shift;
    Q[i][i] = 1;
  }
  for (unsigned k = 0; k < m; k++) {
    double norm = 0;
    for (unsigned i = k; i < m; i++) norm += cabs(A[i][k]) * cabs(A[i][k]);
    norm = sqrt(norm);
    R[k][k] = norm;
    if (norm == 0) continue;
    for (unsigned i = k; i < m; i++) Q[i][k] = A[i][k] / norm;
    for (unsigned j = k + 1; j < m; j++) {
      double complex dot = 0;
      for (unsigned i = k; i < m; i++) dot += conj(Q[i][k]) * A[i][j];
      R[k][j] = dot;
      for (unsigned i = k; i < m; i++) A[i][j] -= Q[i][k] * dot;
    }
  }
  for (unsigned i = 0; i < m; i++)
    for (unsigned j = 0; j < m; j++) {
      double complex sum = (i == j) ? shift : 0;
      for (unsigned k = 0; k < m; k++) sum += R[i][k] * Q[k][j];
      A[i][j] = sum;
    }
}

void qr_eigenvalues(unsigned n, double complex A[n][n], double complex evals[n]) {
  if (n > 0 && (!A || !evals)) return;
  unsigned m = n, iter = 0;
  const double eps = 1e-12;
  while (m > 0) {
    if (m == 1) {
      evals[0] = A[0][0];
      break;
    }
    double row_norm = 0;
    for (unsigned j = 0; j < m - 1; j++) row_norm += cabs(A[m - 1][j]);
    double tol = eps * (cabs(A[m - 2][m - 2]) + cabs(A[m - 1][m - 1]));
    if (row_norm <= (tol > 0 ? tol : eps)) {
      evals[m - 1] = A[m - 1][m - 1];
      m--;
      iter = 0;
      continue;
    }
    double complex shift;
    if (iter > 0 && iter % 10 == 0) {
      shift = cabs(A[m - 1][m - 2]) + 0.5 * I;
    } else {
      double complex a = A[m - 2][m - 2], b = A[m - 2][m - 1];
      double complex c = A[m - 1][m - 2], d = A[m - 1][m - 1];
      double complex trace = a + d;
      double complex s = csqrt(trace * trace - 4 * (a * d - b * c));
      double complex r1 = 0.5 * (trace + s), r2 = 0.5 * (trace - s);
      shift = (cabs(r1 - d) < cabs(r2 - d)) ? r1 : r2;
    }
    qr_step(m, n, A, shift);
    iter++;
  }
}

void qr_real_eigenvalues(unsigned n, const double A[n][n], double evals[n]) {
  double complex C[n][n], cevals[n];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      C[i][j] = A[i][j];
  qr_eigenvalues(n, C, cevals);
  for (unsigned i = 0; i < n; i++) evals[i] = creal(cevals[i]);
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = i + 1; j < n; j++)
      if (evals[j] < evals[i]) {
        double t = evals[i];
        evals[i] = evals[j];
        evals[j] = t;
      }
}

void freeMatrix(double **matrix, unsigned m) {
  if (!matrix) return;
  for (unsigned i = 0; i < m; i++) free(matrix[i]);
  free(matrix);
}

double calculateEuclideanNorm(double *a, unsigned n) {
  if (!a) return 0;
  double norm = 0;
  for (unsigned i = 0; i < n; i++) norm += a[i] * a[i];
  return sqrt(norm);
}

[[nodiscard]] double **allocate_zero_matrix(unsigned m, unsigned n) {
  double **matrix = malloc(m * sizeof(double *));
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < m; u++) {
    matrix[u] = calloc(n, sizeof(double));
    if (!matrix[u]) {
      for (unsigned v = 0; v < u; v++) free(matrix[v]);
      free(matrix);
      return nullptr;
    }
  }
  return matrix;
}



bool is_valid(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  return true;
}

bool isEmpty(const Graph *g) {
  return g && g->size == 0;
}

bool isTrivial(const Graph *g) {
  return g && g->size == 1 && g->edges && !g->edges[0];
}

bool isEdgeless(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (g->edges[v])
      return false;
  return true;
}

bool isRegular(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned outdegrees[g->size] = {};
  unsigned indegrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        outdegrees[v]++;
        indegrees[e->destination]++;
      }
  for (unsigned v = 1; v < g->size; v++)
    if (outdegrees[0] != outdegrees[v] || indegrees[0] != indegrees[v])
      return false;
  return true;
}

bool isComplete(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  bool visited[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++) visited[v] = false;
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        visited[e->destination] = true;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !visited[v])
        return false;
  }
  return true;
}

bool hasSelfLoops(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == v)
        return true;
  return false;
}

bool isBalanced(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  int balance[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        balance[v]++;
        balance[e->destination]--;
      }
  for (unsigned v = 0; v < g->size; v++)
    if (balance[v] != 0)
      return false;
  return true;
}

static void isEulerianUndirected_traverseGraph(const Graph *g, unsigned v, bool visited[g->size]) {
  visited[v] = true;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && !visited[e->destination])
      isEulerianUndirected_traverseGraph(g, e->destination, visited);
}

bool isEulerianUndirected(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;

  unsigned degrees[g->size] = {};
  bool visited[g->size] = {};
  unsigned first_active = g->size;

  for (unsigned v = 0; v < g->size; v++) {
    for (const Edge *e = g->edges[v]; e; e = e->next) degrees[v]++;
    if (degrees[v] > 0 && first_active == g->size) first_active = v;
  }

  if (first_active < g->size) {
    isEulerianUndirected_traverseGraph(g, first_active, visited);

    for (unsigned v = 0; v < g->size; v++)
      if (degrees[v] > 0 && !visited[v])
        return false;
  }

  unsigned odd_count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (degrees[v] % 2 != 0)
      odd_count++;

  return odd_count == 0 || odd_count == 2;
}

static void isEulerianDirected_checkReachability(const Graph *g, unsigned v, bool visited[]) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && !visited[e->destination])
      isEulerianDirected_checkReachability(g, e->destination, visited);
}

bool isEulerianDirected(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned in_degree[g->size] = {};
  unsigned out_degree[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        out_degree[v]++;
        in_degree[e->destination]++;
      }
  for (unsigned v = 0; v < g->size; v++)
    if (in_degree[v] != out_degree[v])
      return false;
  unsigned start = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++)
    if (out_degree[v] > 0) {
      start = v;
      break;
    }
  if (start == UINT_MAX) return true;
  bool visited[g->size] = {};
  isEulerianDirected_checkReachability(g, start, visited);
  for (unsigned i = 0; i < g->size; i++)
    if (out_degree[i] > 0 && !visited[i])
      return false;
  return true;
}

bool isWeaklyConnected(const Graph *g) {
  if (!g) return false;
  if (g->size <= 1) return true;
  if (!g->edges) return false;
  bool visited[g->size] = {};
  unsigned queue[g->size];
  unsigned head = 0, tail = 0;
  visited[0] = true;
  queue[tail++] = 0;
  while (head < tail) {
    unsigned u = queue[head++];
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && !visited[e->destination]) {
        visited[e->destination] = true;
        queue[tail++] = e->destination;
      }
    for (unsigned v = 0; v < g->size; v++)
      if (!visited[v])
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination == u) {
            visited[v] = true;
            queue[tail++] = v;
            break;
          }
  }
  return tail == g->size;
}

static void isStronglyConnectedDfs(const Graph *g, unsigned v, bool visited[g->size]) {
  visited[v] = true;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && !visited[e->destination])
      isStronglyConnectedDfs(g, e->destination, visited);
}

bool isStronglyConnected(const Graph *g) {
  if (!g) return false;
  if (g->size <= 1) return true;
  if (!g->edges) return false;
  for (unsigned u = 0; u < g->size; u++) {
    bool visited[g->size] = {};
    isStronglyConnectedDfs(g, u, visited);
    for (unsigned v = 0; v < g->size; v++)
      if (!visited[v])
        return false;
  }
  return true;
}

bool isBipartite(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned colors[g->size] = {}, stack[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    if (colors[u] != 0) continue;
    unsigned top = 0;
    stack[top++] = u;
    colors[u] = 1;
    while (top > 0) {
      unsigned v = stack[--top], c = 3 - colors[v];
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (e->destination >= g->size) continue;
        if (colors[e->destination] == 0) {
          colors[e->destination] = c;
          stack[top++] = e->destination;
        } else if (colors[e->destination] == colors[v]) {
          return false;
        }
      }
    }
  }
  return true;
}

bool isUndirected(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (v == e->destination) {
        if (count_matching_weighted_edges(g, v, e->destination, e->weight) % 2 != 0)
          return false;
      } else {
        if (count_matching_weighted_edges(g, v, e->destination, e->weight) != count_matching_weighted_edges(g, e->destination, v, e->weight))
          return false;
      }
    }
  return true;
}

bool has_parallel_edges(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e1 = g->edges[v]; e1; e1 = e1->next)
      for (Edge *e2 = e1->next; e2; e2 = e2->next)
        if (e1->destination == e2->destination)
          return true;
  return false;
}

bool isDirectedForest(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned in_degree[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size || ++in_degree[e->destination] > 1) return false;
  unsigned queue[g->size], head = 0, tail = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (in_degree[v] == 0)
      queue[tail++] = v;
  while (head < tail)
    for (Edge *e = g->edges[queue[head++]]; e; e = e->next)
      queue[tail++] = e->destination;
  return tail == g->size;
}

bool isUndirectedForest(const Graph *g) {
  return isUndirected(g) && !hasUndirectedCycle(g);
}

static void is_directed_tree_helper(const Graph *graph, unsigned vertex, bool *visited) {
  visited[vertex] = true;
  for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
    if (!visited[edge->destination])
      is_directed_tree_helper(graph, edge->destination, visited);
}

bool is_directed_tree(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return false;
  unsigned degrees[graph->size] = {};
  unsigned total = 0, root = 0, count = 0;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next) {
      if (edge->destination >= graph->size) return false;
      degrees[edge->destination]++;
      total++;
    }
  if (total != graph->size - 1) return false;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (degrees[vertex] == 0) {
      root = vertex;
      count++;
    }
  if (count != 1) return false;
  bool visited[graph->size] = {};
  is_directed_tree_helper(graph, root, visited);
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (!visited[vertex]) return false;
  return true;
}

bool isUndirectedTree(const Graph *g) {
  return isUndirected(g) && !hasUndirectedCycle(g) && isWeaklyConnected(g);
}

bool is_directed_path_graph(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return true;
  unsigned start = g->size, zero = 0, in[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) {
    unsigned out = 0;
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination >= g->size) return false;
      in[e->destination]++;
      out++;
    }
    if (out > 1) return false;
    if (out == 0) zero++;
  }
  for (unsigned v = 0; v < g->size; v++) {
    if (in[v] > 1) return false;
    if (in[v] == 0) start = v;
  }
  if (start == g->size || zero != 1) return false;
  unsigned current = start, count = 0;
  while (current != g->size) {
    count++;
    unsigned next = g->size;
    for (Edge *e = g->edges[current]; e; e = e->next) next = e->destination;
    current = next;
  }
  return count == g->size;
}

bool is_undirected_path_graph(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return true;
  unsigned start = g->size, total = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = 0;
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination >= g->size) return false;
      degree++;
    }
    if (degree > 2) return false;
    if (degree <= 1) start = v;
    total += degree;
  }
  if (start == g->size || total != 2 * (g->size - 1)) return false;
  unsigned current = start, previous = g->size, count = 0;
  while (current != g->size) {
    count++;
    unsigned next = g->size;
    for (Edge *e = g->edges[current]; e; e = e->next)
      if (e->destination != previous)
        next = e->destination;
    previous = current;
    current = next;
  }
  return count == g->size;
}

bool isCycleGraph(const Graph *g) {
  return getSize(g) >= 3 && !hasSelfLoops(g) && !has_parallel_edges(g) && isUndirected(g) && isWeaklyConnected(g) && isKRegular(g, 2);
}

bool isStarGraph(const Graph *g) {
  if (!g || g->size < 2 || !isUndirected(g)) return false;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == g->size - 1)
      count++;
    else if (get_out_degree(g, v) != 1)
      return false;
  return (g->size == 2 && count == 2) || (g->size > 2 && count == 1);
}

bool isWheelGraph(const Graph *g) {
  if (!is_valid(g) || g->size < 4 || !isUndirected(g)) return false;
  unsigned hub;
  unsigned hubCount = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == g->size - 1) {
      hub = v;
      hubCount++;
    } else if (get_out_degree(g, v) != 3) {
      return false;
    }
  if ((g->size == 4 && hubCount != 4) || (g->size > 4 && hubCount != 1)) return false;
  unsigned visitedCount = 0;
  unsigned previous = hub;
  unsigned current = hub;
  do {
    visitedCount++;
    unsigned next = UINT_MAX;
    for (Edge *e = g->edges[current]; e && next == UINT_MAX; e = e->next)
      if (e->destination != hub && e->destination != previous)
        next = e->destination;
    previous = current;
    current = next;
  } while (current != UINT_MAX);
  return visitedCount == g->size;
}

bool hasIsolatedVertices(const Graph *g) {
  bool *isolated = getIsolatedVertices(g);
  if (!g || !isolated) return false;
  bool b = false;
  for (unsigned v = 0; v < g->size && !b; v++) b = b || isolated[v];
  free(isolated);
  return b;
}

bool isTournament(const Graph *g) {
  if (!is_valid(g)) return false;
  unsigned *m = malloc(g->size * g->size * sizeof(unsigned *));
  if (!m) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      m[v * g->size + e->destination] += 1;
  bool b = true;
  for (unsigned v = 0; v < g->size && b; v++)
    b = b && m[v * g->size + v] == 0;
  for (unsigned u = 0; u < g->size && b; u++)
    for (unsigned v = u + 1; v < g->size && b; v++)
      b = b && m[u * g->size + v] + m[v * g->size + u] == 1;
  free(m);
  return b;
}

bool hasNegativeWeights(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight < 0)
        return true;
  return false;
}

bool hasInfiniteWeights(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight == INFINITY)
        return true;
  return false;
}

bool isCubic(const Graph *g) {
  return isKRegular(g, 3);
}

static bool hasDirectedCycleDfs(const Graph *g, unsigned v, char visited[g->size]) {
  visited[v] = 1;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (visited[e->destination] == 1 || (visited[e->destination] == 0 && hasDirectedCycleDfs(g, e->destination, visited)))
      return true;
  visited[v] = 2;
  return false;
}

bool hasDirectedCycle(const Graph *g) {
  if (!is_valid(g)) return false;
  char visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (visited[v] == 0 && hasDirectedCycleDfs(g, v, visited))
      return true;
  return false;
}

static bool hasUndirectedCycleDfs(const Graph *g, unsigned v, unsigned parent, bool visited[g->size]) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && visited[e->destination]) {
      if (e->destination != parent)
        return true;
    } else if (hasUndirectedCycleDfs(g, e->destination, v, visited)) {
      return true;
    }
  return false;
}

bool hasUndirectedCycle(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return false;
  bool visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v] && hasUndirectedCycleDfs(g, v, UINT_MAX, visited))
      return true;
  return false;
}

bool hasNegativeCycle(const Graph *g) {
  if (!is_valid(g)) return false;
  double distances[g->size] = {};
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned v = 0; v < g->size; v++)
      for (const Edge *e = g->edges[v]; e; e = e->next)
        if (distances[v] + e->weight < distances[e->destination])
          distances[e->destination] = distances[v] + e->weight;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (distances[v] + e->weight < distances[e->destination])
        return true;
  return false;
}

static bool is_self_complementary_recursive(const Graph *g, unsigned *permutation, unsigned v) {
  if (v >= g->size) return is_self_complement(g, permutation);
  for (unsigned u = v; u < g->size; u++) {
    unsigned temporary = permutation[v];
    permutation[v] = permutation[u];
    permutation[u] = temporary;
    if (is_self_complementary_recursive(g, permutation, v + 1)) return true;
    permutation[u] = permutation[v];
    permutation[v] = temporary;
  }
  return false;
}

bool is_self_complementary(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  unsigned permutation[g->size];
  for (unsigned v = 0; v < g->size; v++) permutation[v] = v;
  return is_self_complementary_recursive(g, permutation, 0);
}

bool isChordal(const Graph *g) {
  if (!g) return false;
  bool removed[g->size] = {};
  for (unsigned step = 0; step < g->size; step++) {
    unsigned simplicial = UINT_MAX;
    for (unsigned u = 0; u < g->size && simplicial == UINT_MAX; u++) {
      if (removed[u]) continue;
      bool connected = true;
      for (Edge *e1 = g->edges[u]; e1 && connected; e1 = e1->next) {
        unsigned v = e1->destination;
        if (u == v || removed[v]) continue;
        for (Edge *e2 = e1->next; e2 && connected; e2 = e2->next) {
          unsigned w = e2->destination;
          if (u == w || v == w || removed[w]) continue;
          if (!has_directed_edge(g, v, w) && !has_directed_edge(g, w, v)) connected = false;
        }
      }
      if (connected) simplicial = u;
    }
    if (simplicial == UINT_MAX) return false;
    removed[simplicial] = true;
  }
  return true;
}

static void computeCliqueNumberRecursive(
  const Graph *g, const bool *active, unsigned v, bool *current, unsigned currentSize, unsigned *maximumSize)
{
  if (v == g->size) {
    if (currentSize > *maximumSize) *maximumSize = currentSize;
    return;
  }
  if (active[v]) {
    bool addable = true;
    for (unsigned u = 0; u < v; u++)
      if (current[u] && (!has_directed_edge(g, u, v) || !has_directed_edge(g, v, u)))
        addable = false;
    if (addable) {
      current[v] = true;
      computeCliqueNumberRecursive(g, active, v + 1, current, currentSize + 1, maximumSize);
      current[v] = false;
    }
  }
  computeCliqueNumberRecursive(g, active, v + 1, current, currentSize, maximumSize);
}

static unsigned computeCliqueNumber(const Graph *g, const bool *active) {
  bool *current = calloc(g->size, sizeof(bool));
  if (!current) return 0;
  unsigned maximum = 0;
  computeCliqueNumberRecursive(g, active, 0, current, 0, &maximum);
  free(current);
  return maximum;
}

static bool canColor(const Graph *g, const bool *active, unsigned v, unsigned *colors, unsigned numberColors) {
  if (v == g->size) return true;
  if (!active[v]) return canColor(g, active, v + 1, colors, numberColors);
  for (unsigned c = 0; c < numberColors; c++) {
    bool conflict = false;
    for (unsigned u = 0; u < v; u++)
      if (active[u] && colors[u] == c && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u)))
        conflict = true;
    if (!conflict) {
      colors[v] = c;
      if (canColor(g, active, v + 1, colors, numberColors)) return true;
    }
  }
  return false;
}

static unsigned computeChromaticNumber(const Graph *g, const bool *active) {
  unsigned *colors = malloc(g->size * sizeof(unsigned));
  if (!colors) return 0;
  for (unsigned numberColors = 0; numberColors <= g->size; numberColors++)
    if (canColor(g, active, 0, colors, numberColors)) {
      free(colors);
      return numberColors;
    }
  free(colors);
  return 0;
}

static bool verifyAllInducedSubgraphs(const Graph *g, unsigned v, bool *active, unsigned activeCount) {
  if (v == g->size) {
    unsigned omega = computeCliqueNumber(g, active);
    unsigned chi = computeChromaticNumber(g, active);
    return omega == chi;
  }
  active[v] = false;
  if (!verifyAllInducedSubgraphs(g, v + 1, active, activeCount)) return false;
  active[v] = true;
  if (!verifyAllInducedSubgraphs(g, v + 1, active, activeCount + 1)) return false;
  return true;
}

bool isPerfect(const Graph *g) {
  if (!g || g->size == 0) return true;
  bool *active = calloc(g->size, sizeof(bool));
  if (!active) return false;
  bool result = verifyAllInducedSubgraphs(g, 0, active, 0);
  free(active);
  return result;
}

static bool holdsForbidden(unsigned n, bool adjacent[n][n], bool active[n]) {
  for (unsigned a = 0; a < n; a++) if (active[a])
  for (unsigned b = a + 1; b < n; b++) if (active[b] && adjacent[a][b])
  for (unsigned c = b + 1; c < n; c++) if (active[c] && adjacent[a][c] && adjacent[b][c])
  for (unsigned d = c + 1; d < n; d++) if (active[d] && adjacent[a][d] && adjacent[b][d] && adjacent[c][d])
  for (unsigned e = d + 1; e < n; e++) if (active[e] && adjacent[a][e] && adjacent[b][e] && adjacent[c][e] && adjacent[d][e])
    return true;
  for (unsigned l1 = 0; l1 < n; l1++) if (active[l1])
  for (unsigned r1 = 0; r1 < n; r1++) if (active[r1] && adjacent[l1][r1])
  for (unsigned l2 = l1 + 1; l2 < n; l2++) if (active[l2] && adjacent[l2][r1])
  for (unsigned r2 = r1 + 1; r2 < n; r2++) if (active[r2] && adjacent[l1][r2] && adjacent[l2][r2])
  for (unsigned l3 = l2 + 1; l3 < n; l3++) if (active[l3] && adjacent[l3][r1] && adjacent[l3][r2])
  for (unsigned r3 = r2 + 1; r3 < n; r3++) if (active[r3] && adjacent[l1][r3] && adjacent[l2][r3] && adjacent[l3][r3])
    return true;
  return false;
}

static bool checkMinors(unsigned n, bool adjacent[n][n], bool active[n]) {
  if (holdsForbidden(n, adjacent, active)) return false;
  for (unsigned u = 0; u < n; u++) if (active[u])
    for (unsigned v = u + 1; v < n; v++) if (active[v] && adjacent[u][v]) {
      adjacent[u][v] = adjacent[v][u] = false;
      if (!checkMinors(n, adjacent, active)) return false;
      adjacent[u][v] = adjacent[v][u] = true;

      bool backup[n];
      for (unsigned w = 0; w < n; w++) backup[w] = adjacent[u][w];
      for (unsigned w = 0; w < n; w++) if (adjacent[v][w]) adjacent[u][w] = adjacent[w][u] = true;
      adjacent[u][u] = false;
      active[v] = false;
      if (!checkMinors(n, adjacent, active)) return false;
      active[v] = true;
      for (unsigned w = 0; w < n; w++) adjacent[u][w] = adjacent[w][u] = backup[w];
    }
  return true;
}

bool isPlanar(const Graph *g) {
  if (!g || !g->edges || g->size < 5) return true;
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v != e->destination && e->destination < g->size)
        adjacent[v][e->destination] = adjacent[e->destination][v] = true;
  bool active[g->size];
  for (unsigned v = 0; v < g->size; v++) active[v] = true;
  return checkMinors(g->size, adjacent, active);
}

bool isOuterplanar(const Graph *g) {
  if (!g) return false;
  if (g->size <= 3) return true;
  if (!g->edges) return false;
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination] = true;
        adjacent[e->destination][v] = true;
      }
  bool progress, removed[g->size] = {};
  do {
    progress = false;
    for (unsigned u = 0; u < g->size; u++) {
      if (removed[u]) continue;
      unsigned degree = 0, neighbors[2];
      for (unsigned v = 0; v < g->size; v++)
        if (!removed[v] && adjacent[u][v] && u != v) {
          if (degree < 2) neighbors[degree] = v;
          degree++;
        }
      if (degree == 2) {
        adjacent[neighbors[0]][neighbors[1]] = true;
        adjacent[neighbors[1]][neighbors[0]] = true;
      }
      if (degree <= 2) {
        removed[u] = true;
        progress = true;
      }
    }
  } while (progress);
  for (unsigned v = 0; v < g->size; v++)
    if (!removed[v])
      return false;
  return true;
}

bool isSelfCentered(const Graph *g) {
  if (!g) return false;
  if (g->size <= 1) return true;
  if (!g->edges) return false;
  double distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : INFINITY;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && e->weight < distance[u][e->destination])
        distance[u][e->destination] = e->weight;
  }
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] + distance[w][v] < distance[u][v])
          distance[u][v] = distance[u][w] + distance[w][v];
  double target_eccentricity;
  for (unsigned u = 0; u < g->size; u++) {
    double current_eccentricity = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (distance[u][v] > current_eccentricity)
        current_eccentricity = distance[u][v];
    if (current_eccentricity == INFINITY) return false;
    if (u == 0)
      target_eccentricity = current_eccentricity;
    else if (current_eccentricity != target_eccentricity)
      return false;
  }
  return true;
}

bool isDistanceRegular(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++) {
    bool visited[g->size] = {};
    for (const Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination == v || e->destination >= g->size || visited[e->destination]) return false;
      visited[e->destination] = true;
    }
  }
  unsigned distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : UINT_MAX;
  unsigned queue[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    unsigned head = 0, tail = 0;
    queue[tail++] = u;
    while (head < tail) {
      unsigned v = queue[head++];
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (distance[u][e->destination] == UINT_MAX) {
          distance[u][e->destination] = distance[u][v] + 1;
          queue[tail++] = e->destination;
        }
    }
  }
  unsigned diameter = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (distance[u][v] == UINT_MAX || distance[u][v] != distance[v][u]) return false;
      if (distance[u][v] > diameter) diameter = distance[u][v];
    }
  unsigned b_parameter[diameter + 1];
  unsigned c_parameter[diameter + 1];
  bool seen[diameter + 1] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      unsigned count_b = 0, count_c = 0;
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (distance[u][e->destination] == distance[u][v] + 1) count_b++;
        else if (distance[u][v] > 0 && distance[u][e->destination] == distance[u][v] - 1) count_c++;
      }
      if (!seen[distance[u][v]]) {
        b_parameter[distance[u][v]] = count_b;
        c_parameter[distance[u][v]] = count_c;
        seen[distance[u][v]] = true;
      } else if (b_parameter[distance[u][v]] != count_b || c_parameter[distance[u][v]] != count_c) {
        return false;
      }
    }
  return true;
}

bool hasHamiltonianPathSufficientCondition(const Graph *g) {
  if (!g) return false;
  if (g->size < 2) return true;
  if (!g->edges) return false;
  unsigned n = g->size, degree[n] = {};
  bool adjacent[n][n];
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      adjacent[u][v] = (u == v);
  for (unsigned u = 0; u < n; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && !adjacent[u][e->destination]) {
        adjacent[u][e->destination] = true;
        degree[u]++;
      }
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++)
      if (!adjacent[u][v] && degree[u] + degree[v] < n - 1)
        return false;
  return true;
}

bool is_permutation_graph(const Graph *g) {
  if (!g || g->size < 4) return true;
  bool grid[g->size][g->size];
  for (unsigned phase = 0; phase < 2; phase++) {
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        grid[u][v] = u != v && has_directed_edge(g, u, v) ^ phase;
    for (bool dirty = true; dirty; ) {
      dirty = false;
      for (unsigned u = 0; u < g->size; u++)
        for (unsigned v = 0; v < g->size; v++)
          if (grid[u][v])
            for (unsigned w = 0; w < g->size; w++)
              if (u != w && v != w && grid[v][w] && !grid[u][w]) {
                if (grid[w][u]) return false;
                grid[u][w] = dirty = true;
                grid[w][v] = grid[v][u] = false;
              }
    }
  }
  return true;
}

static bool is_interval_graph_recursive(const Graph *g, unsigned *list, unsigned depth) {
  if (depth >= g->size) {
    for (unsigned first = 0; first < depth; first++)
      for (unsigned second = first + 1; second < depth; second++)
        for (unsigned third = second + 1; third < depth; third++) {
          bool left = false, right = false;
          for (Edge *e = g->edges[list[first]]; e; e = e->next) {
            if (e->destination == list[second]) left = true;
            if (e->destination == list[third]) right = true;
          }
          for (Edge *e = g->edges[list[third]]; e; e = e->next)
            if (e->destination == list[first]) right = true;
          for (Edge *e = g->edges[list[second]]; e; e = e->next)
            if (e->destination == list[first]) left = true;
          if (right && !left) return false;
        }
    return true;
  }
  for (unsigned v = depth; v < g->size; v++) {
    unsigned swap = list[depth]; list[depth] = list[v]; list[v] = swap;
    if (is_interval_graph_recursive(g, list, depth + 1)) return true;
    list[v] = list[depth]; list[depth] = swap;
  }
  return false;
}

bool is_interval_graph(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return true;
  unsigned list[g->size];
  for (unsigned v = 0; v < g->size; v++) list[v] = v;
  return is_interval_graph_recursive(g, list, 0);
}

bool has_sources(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return false;
  bool seen[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        seen[e->destination] = true;
  for (unsigned v = 0; v < g->size; v++)
    if (!seen[v])
      return true;
  return false;
}

bool has_sinks(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!g->edges[v])
      return true;
  return false;
}

static bool has_path_of_length(const Graph *g, unsigned current, unsigned target, unsigned k, bool *visited) {
  if (k == 0) return current == target;
  if (current == target) return false;
  visited[current] = true;
  for (Edge *e = g->edges[current]; e; e = e->next) {
    unsigned next = e->destination;
    if (!visited[next])
      if (has_path_of_length(g, next, target, k - 1, visited)) {
        visited[current] = false;
        return true;
      }
  }
  visited[current] = false;
  return false;
}

bool is_panconnected(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return false;
  bool *visited = calloc(g->size, sizeof(bool));
  if (!visited) return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        for (unsigned k = 1; k < g->size; k++)
          if (!has_path_of_length(g, u, v, k, visited)) {
            free(visited);
            return false;
          }
  free(visited);
  return true;
}

bool isKRegular(const Graph *g, unsigned k) {
  if (!g) return true;
  for (unsigned v = 0; v < g->size; v++)
    if (getInDegree(g, v) != k || get_out_degree(g, v) != k)
      return false;
  return true;
}

bool is_k_connected(const Graph *g, unsigned k) {
  return calculate_vertex_connectivity(g) >= k;
}

bool is_proper_coloring(const Graph *g, const unsigned *coloring) {
  if (!g || (g->size > 0 && (!g->edges || !coloring))) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size || coloring[v] == coloring[e->destination])
        return false;
  return true;
}

bool is_proper_edge_coloring(const Graph *g, const unsigned *coloring) {
  if (!g || (g->size > 0 && (!g->edges || !coloring))) return false;
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e1 = g->edges[u]; e1; e1 = e1->next) {
      if (u == e1->destination) return false;
      if (u > e1->destination) continue;
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next) {
          if (v > e2->destination) continue;
          if (i < j && coloring[i] == coloring[j])
            if (u == v || u == e2->destination || e1->destination == v || e1->destination == e2->destination)
              return false;
          j++;
        }
      i++;
    }
  return true;
}

bool hasConstantWeights(const Graph *g, double weight) {
  if (!g || !g->edges) return true;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight != weight)
        return false;
  return true;
}

bool isDense(const Graph *g, double threshold) {
  return !g || count_directed_edges(g) >= threshold * g->size * (g->size - 1);
}

bool isIsolated(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 0 && getInDegree(g, v) == 0;
}

bool is_source(const Graph *g, unsigned v) {
  return getInDegree(g, v) == 0 && get_out_degree(g, v) > 0;
}

bool is_sink(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 0 && getInDegree(g, v) > 0;
}

bool isUniversalSource(const Graph *g, unsigned v) {
  return g && getInDegree(g, v) == 0 && get_out_degree(g, v) == g->size - 1;
}

bool isUniversalSink(const Graph *g, unsigned v) {
  return g && get_out_degree(g, v) == 0 && getInDegree(g, v) == g->size - 1;
}

bool isDirectedLeaf(const Graph *g, unsigned v) {
  return get_out_degree(g, v) + getInDegree(g, v) == 1;
}

bool is_undirected_leaf(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return false;
  unsigned degree = 0;
  for (Edge *e = g->edges[v]; e; e = e->next) {
    if (e->destination >= g->size) return false;
    degree++;
  }
  return degree == 1;
}

bool canReachAll(const Graph *g, unsigned v) {
  bool *reachable = getVerticesReachableFrom(g, v);
  if (!g || !reachable) return false;
  bool b = true;
  for (unsigned v = 0; v < g->size && b; v++) b = b && reachable[v];
  free(reachable);
  return b;
}

bool isArticulationVertex(const Graph *g, unsigned v) {
  Graph *g2 = copy_graph(g);
  deleteVertex(g2, v);
  unsigned n = count_components(g2);
  destroy_graph(g2);
  return n > count_components(g);
}

bool isSimplicial(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return false;
  for (const Edge *e1 = g->edges[v]; e1; e1 = e1->next)
    for (const Edge *e2 = e1->next; e2; e2 = e2->next) {
      unsigned v2 = e1->destination, v3 = e2->destination;
      if (v != v2 && v != v3 && v2 != v3 && !has_directed_edge(g, v2, v3) && !has_directed_edge(g, v3, v2)) return false;
    }
  return true;
}

static bool isCactusDfs(
  const Graph *g,
  unsigned v,
  unsigned parent,
  bool visited[g->size],
  unsigned depth[g->size],
  unsigned parent_node[g->size],
  unsigned cycle_count[g->size])
{
  visited[v] = true;
  for (const Edge *e = g->edges[v]; e; e = e->next) {
    if (e->destination >= g->size) continue;
    if (e->destination == v) return false;
    if (e->destination == parent) {
      parent = UINT_MAX;
      continue;
    }
    if (visited[e->destination]) {
      if (depth[e->destination] < depth[v])
        for (unsigned u = v; u != e->destination; u = parent_node[u]) {
          cycle_count[u]++;
          if (cycle_count[u] > 1) return false;
        }
    } else {
      parent_node[e->destination] = v;
      depth[e->destination] = depth[v] + 1;
      if (!isCactusDfs(g, e->destination, v, visited, depth, parent_node, cycle_count)) return false;
    }
  }
  return true;
}

bool isCactus(const Graph *g) {
  if (!g) return false;
  if (g->size <= 1) return true;
  if (!g->edges) return false;
  bool visited[g->size] = {};
  unsigned depth[g->size] = {};
  unsigned parent_node[g->size];
  unsigned cycle_count[g->size] = {};
  if (!isCactusDfs(g, 0, UINT_MAX, visited, depth, parent_node, cycle_count)) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v])
      return false;
  return true;
}

bool has_directed_edge(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return false;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      return true;
  return false;
}

bool has_undirected_edge(const Graph *g, unsigned u, unsigned v) {
  return has_directed_edge(g, u, v) && has_directed_edge(g, v, u);
}

bool hasPath(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return false;
  bool *visited = calloc(g->size, sizeof(bool));
  unsigned *stack = malloc(g->size * sizeof(unsigned));
  if (!visited || !stack) {
    free(visited);
    free(stack);
    return false;
  }
  int top = 0;
  visited[u] = true;
  stack[top++] = u;
  bool found = false;
  while (top > 0) {
    u = stack[--top];
    if (u == v) {
      found = true;
      break;
    }
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && !visited[e->destination]) {
        visited[e->destination] = true;
        stack[top++] = e->destination;
      }
  }
  free(stack);
  free(visited);
  return found;
}

bool have_common_neighbors(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return false;
  for (Edge *e1 = g->edges[u]; e1; e1 = e1->next)
    for (Edge *e2 = g->edges[v]; e2; e2 = e2->next)
      if (u != e1->destination && v != e2->destination && e1->destination == e2->destination)
        return true;
  return false;
}

bool isDirectedBridge(const Graph *g, unsigned u, unsigned v) {
  Graph *g2 = copy_graph(g);
  delete_first_directed_edge(g2, u, v);
  unsigned n = count_components(g2);
  destroy_graph(g2);
  return n > count_components(g);
}

static void tarjan_dfs(
  const Graph *g,
  unsigned u,
  unsigned parent_node,
  unsigned *timer,
  unsigned discovery[g->size],
  unsigned low[g->size],
  unsigned target_u,
  unsigned target_v,
  bool *is_bridge)
{
  discovery[u] = low[u] = ++(*timer);
  bool skipped_parent = false;
  for (Edge *e = g->edges[u]; e; e = e->next) {
    unsigned v = e->destination;
    if (v >= g->size) continue;
    if (v == parent_node && !skipped_parent) {
      skipped_parent = true;
      continue;
    }
    if (discovery[v] == 0) {
      tarjan_dfs(g, v, u, timer, discovery, low, target_u, target_v, is_bridge);
      if (low[v] < low[u]) low[u] = low[v];
      if (low[v] > discovery[u])
        if ((u == target_u && v == target_v) || (u == target_v && v == target_u))
          *is_bridge = true;
    } else if (discovery[v] < low[u]) {
      low[u] = discovery[v];
    }
  }
}

bool is_undirected_bridge(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return false;
  bool edge_exists = false;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v) {
      edge_exists = true;
      break;
    }
  if (!edge_exists) return false;
  unsigned discovery[g->size] = {};
  unsigned low[g->size] = {};
  unsigned timer = 0;
  bool is_bridge = false;
  for (unsigned w = 0; w < g->size; w++)
    if (discovery[w] == 0)
      tarjan_dfs(g, w, g->size, &timer, discovery, low, u, v, &is_bridge);
  return is_bridge;
}

bool has_weighted_directed_edge(const Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size) return false;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v && e->weight == weight)
      return true;
  return false;
}

bool hasWeightedUndirectedEdge(const Graph *g, unsigned u, unsigned v, double weight) {
  return has_weighted_directed_edge(g, u, v, weight) && has_weighted_directed_edge(g, v, u, weight);
}

bool isTriangle(const Graph *g, unsigned u, unsigned v, unsigned w) {
  return u != v && v != w && w != u && has_directed_edge(g, u, v) && has_directed_edge(g, v, w) && has_directed_edge(g, w, u);
}

bool is_clique(const Graph *g, const bool *set) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!set) return false;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (unsigned v = u + 1; v < g->size; v++)
        if (set[v])
          if (!has_directed_edge(g, u, v) || !has_directed_edge(g, v, u))
            return false;
  return true;
}

bool is_maximal_clique(const Graph *g, const bool *set) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!set) return false;
  if (!is_clique(g, set)) return false;
  bool copy[g->size];
  for (unsigned v = 0; v < g->size; v++) copy[v] = set[v];
  for (unsigned v = 0; v < g->size; v++)
    if (!copy[v]) {
      copy[v] = true;
      if (is_clique(g, copy)) return false;
      copy[v] = false;
    }
  return true;
}

bool is_maximum_clique(const Graph *g, const bool *set) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!set) return false;
  if (!is_clique(g, set)) return false;
  unsigned size = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v])
      size++;
  return size == calculate_clique_number(g);
}

bool isIndependentSet(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return true;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          return false;
  return true;
}

bool isVertexCover(const Graph *g, const bool *set) {
  if (!g || !g->edges) return true;
  for (unsigned u = 0; u < g->size; u++)
    if (!set || !set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (!set || e->destination >= g->size || !set[e->destination])
          return false;
  return true;
}

bool is_dominating_set(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!is_dominated_vertex(g, set, v))
      return false;
  return true;
}

bool is_total_dominating_set(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!is_totally_dominated_vertex(g, set, v))
      return false;
  return true;
}

static void is_connected_subset_dfs(const Graph *g, const bool *set, unsigned v, bool visited[g->size], unsigned *count) {
  visited[v] = true;
  (*count)++;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && set[e->destination] && !visited[e->destination])
      is_connected_subset_dfs(g, set, e->destination, visited, count);
}

bool is_connected_subset(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return false;
  unsigned subset_size = get_subset_size(g, set);
  if (subset_size == 0) return true;
  unsigned start = get_first_vertex_in_subset(g, set);
  bool visited[g->size] = {};
  unsigned count = 0;
  is_connected_subset_dfs(g, set, start, visited, &count);
  return count == subset_size;
}

static bool is_subgraph_cyclic_recursive(const Graph *g, const bool *set, unsigned v, char *state) {
  if (v >= g->size || !set[v] || state[v] == 2) return false;
  if (state[v] == 1) return true;
  state[v] = 1;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (is_subgraph_cyclic_recursive(g, set, e->destination, state))
      return true;
  state[v] = 2;
  return false;
}

bool is_subgraph_cyclic(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return false;
  char state[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (is_subgraph_cyclic_recursive(g, set, v, state))
      return true;
  return false;
}

bool is_dominated_vertex(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  if (set[v]) return true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (set[e->destination])
      return true;
  return false;
}

bool is_totally_dominated_vertex(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && set[e->destination])
      return true;
  return false;
}

bool is_clique_extension(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u] && (!has_directed_edge(g, u, v) || !has_directed_edge(g, v, u)))
      return false;
  return true;
}

bool is_roman_dominating_set(const Graph *g, const char *set) {
  if (!g || (g->size > 0 && !set)) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v] < 0 || set[v] > 2 || !is_roman_dominated_vertex(g, set, v))
      return false;
  return true;
}

bool is_roman_dominated_vertex(const Graph *g, const char *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  if (set[v] == 1 || set[v] == 2) return true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && set[e->destination] == 2)
      return true;
  return false;
}

bool isTopologicalSort(const Graph *g, const unsigned *sequence) {
  if (!is_valid(g) || (g->size > 0 && !sequence)) return false;
  unsigned position[g->size];
  for (unsigned i = 0; i < g->size; i++)
    position[sequence[i]] = i;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (position[v] >= position[e->destination])
        return false;
  return true;
}

bool is_maximal_matching(const Graph *graph, const unsigned *matching) {
  if (!graph || (graph->size > 0 && (!graph->edges || !matching))) return false;
  for (unsigned vertex = 0; vertex < graph->size; vertex++) {
    bool found = false;
    for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next) {
      if (edge->destination >= graph->size) return false;
      if (matching[vertex] >= graph->size && matching[edge->destination] >= graph->size && vertex != edge->destination) return false;
      if (matching[vertex] == edge->destination) found = true;
    }
    if (matching[vertex] == vertex) return false;
    if (matching[vertex] < graph->size) {
      if (matching[matching[vertex]] != vertex) return false;
      if (!found) return false;
    }
  }
  return true;
}

bool is_perfect_matching(const Graph *g, const unsigned *matching) {
  if (!g || (g->size > 0 && (!g->edges || !matching))) return false;
  if (g->size % 2 != 0) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (matching[v] >= g->size || matching[v] == v || matching[matching[v]] != v || !has_directed_edge(g, v, matching[v]))
      return false;
  return true;
}

bool is_automorphism(const Graph *g, const unsigned *mapping) {
  if (!g || (g->size > 0 && (!g->edges || !mapping))) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  for (unsigned v = 0; v < g->size; v++)
    if (mapping[v] >= g->size)
      return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && mapping[u] == mapping[v])
        return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      unsigned m = count_matching_weighted_edges(g, v, e->destination, e->weight);
      unsigned n = count_matching_weighted_edges(g, mapping[v], mapping[e->destination], e->weight);
      if (m != n) return false;
    }
  return true;
}

bool is_self_complement(const Graph *g, const unsigned *mapping) {
  if (!g || (g->size > 0 && (!g->edges || !mapping))) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size || v == e->destination || count_matching_edges(g, v, e->destination) >= 2)
        return false;
  for (unsigned v = 0; v < g->size; v++)
    if (mapping[v] >= g->size)
      return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && mapping[u] == mapping[v])
        return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && has_directed_edge(g, u, v) == has_directed_edge(g, mapping[u], mapping[v]))
        return false;
  return true;
}

bool isWalk(const Graph *g, const unsigned *sequence, unsigned length) {
  bool b = sequence || length < 2;
  for (unsigned i = 1; i < length && b; i++)
    b = b && has_directed_edge(g, sequence[i - 1], sequence[i]);
  return b;
}

bool isPath(const Graph *g, const unsigned *sequence, unsigned length) {
  bool b = (sequence || length == 0) && isWalk(g, sequence, length);
  bool *visited = calloc(g->size, sizeof(bool));
  for (unsigned i = 0; i < length && b; i++) {
    b = b && !visited[sequence[i]];
    visited[sequence[i]] = true;
  }
  free(visited);
  return b;
}

bool isHamiltonianPath(const Graph *g, const unsigned *sequence, unsigned length) {
  return g && length == g->size && isPath(g, sequence, length);
}

bool isDirectedTrail(const Graph *g, const unsigned *sequence, unsigned length) {
  Graph *g2 = copy_graph(g);
  bool valid = sequence || length < 2;
  for (unsigned i = 1; i < length && valid; i++)
    if (has_directed_edge(g2, sequence[i - 1], sequence[i]))
      delete_first_directed_edge(g2, sequence[i - 1], sequence[i]);
    else
      valid = false;
  destroy_graph(g2);
  return valid;
}

bool isUndirectedTrail(const Graph *g, const unsigned *sequence, unsigned length) {
  Graph *copy = copy_graph(g);
  bool valid = sequence || length < 2;
  for (unsigned i = 1; i < length && valid; i++)
    if (has_undirected_edge(copy, sequence[i - 1], sequence[i]))
      delete_first_undirected_edge(copy, sequence[i - 1], sequence[i]);
    else
      valid = false;
  destroy_graph(copy);
  return valid;
}

bool isDirectedEulerianPath(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || (g->size > 0 && !g->edges) || (length > 0 && !sequence)) return false;
  if (g->size == 0) return length == 0;
  unsigned unused[g->size][g->size] = {};
  unsigned edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        unused[v][e->destination]++;
        edges++;
      }
  if (length != edges + 1) return length == 0 && edges == 0;
  if (length > 0 && sequence[0] >= g->size) return false;
  for (unsigned i = 1; i < length; i++) {
    if (sequence[i] >= g->size || unused[sequence[i - 1]][sequence[i]] == 0) return false;
    unused[sequence[i - 1]][sequence[i]]--;
  }
  return true;
}

bool isUndirectedEulerianPath(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || (g->size > 0 && !g->edges) || (length > 0 && !sequence)) return false;
  if (g->size == 0) return length == 0;
  unsigned unused[g->size][g->size] = {};
  unsigned edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        unused[v][e->destination]++;
        edges++;
      }
  if (2 * length != edges + 2) return length == 0 && edges == 0;
  if (length > 0 && sequence[0] >= g->size) return false;
  for (unsigned i = 1; i < length; i++) {
    if (sequence[i] >= g->size || unused[sequence[i - 1]][sequence[i]] == 0 || unused[sequence[i]][sequence[i - 1]] == 0 ) return false;
    unused[sequence[i - 1]][sequence[i]]--;
    unused[sequence[i]][sequence[i - 1]]--;
  }
  return true;
}

bool isDirectedCycle(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || g->size == 0 || !sequence || length == 0) return false;
  bool valid = true;
  for (unsigned i = 0; i < length && valid; i++)
    valid = valid && has_directed_edge(g, sequence[i], sequence[(i + 1) % length]);
  return valid;
}

bool is_simple_directed_cycle(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || g->size == 0 || !g->edges || !sequence || length < 2) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  for (unsigned i = 0; i < length; i++)
    if (sequence[i] >= g->size)
      return false;
  if (sequence[0] != sequence[length - 1]) return false;
  for (unsigned i = 1; i < length; i++)
    for (unsigned j = i + 1; j < length; j++)
      if (sequence[i] == sequence[j])
        return false;
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      adjacent[v][e->destination] = true;
  for (unsigned i = 1; i < length; i++)
    if (!adjacent[sequence[i - 1]][sequence[i]])
      return false;
  return true;
}

bool is_simple_undirected_cycle(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || g->size == 0 || !g->edges || !sequence || length < 2) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  unsigned adjacency[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      adjacency[v][e->destination]++;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (adjacency[u][v] != adjacency[v][u])
        return false;
  for (unsigned i = 0; i < length; i++)
    if (sequence[i] >= g->size)
      return false;
  if (sequence[0] != sequence[length - 1]) return false;
  for (unsigned i = 1; i < length; i++)
    for (unsigned j = i + 1; j < length; j++)
      if (sequence[i] == sequence[j])
        return false;
  for (unsigned i = 1; i < length; i++)
    if (adjacency[sequence[i - 1]][sequence[i]] == 0)
      return false;
  if (length == 3 && adjacency[sequence[0]][sequence[1]] < 2) return false;
  return true;
}

bool isHamiltonianCycle(const Graph *g, const unsigned *sequence, unsigned length) {
  return g && length == g->size && is_simple_directed_cycle(g, sequence, length);
}

bool isDirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!sequence || length == 0) return false;
  bool valid = true;
  Graph *copy = copy_graph(g);
  for (unsigned i = 0; i < length && valid; i++)
    if (has_directed_edge(copy, sequence[i], sequence[(i + 1) % length]))
      delete_first_directed_edge(copy, sequence[i], sequence[(i + 1) % length]);
    else
      valid = false;
  destroy_graph(copy);
  return valid;
}

bool isUndirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!sequence || length == 0) return false;
  bool valid = true;
  Graph *copy = copy_graph(g);
  for (unsigned i = 0; i < length && valid; i++)
    if (has_undirected_edge(copy, sequence[i], sequence[(i + 1) % length]))
      delete_first_undirected_edge(copy, sequence[i], sequence[(i + 1) % length]);
    else
      valid = false;
  destroy_graph(copy);
  return valid;
}

bool is_fractional_vertex_cover(const Graph *g, double *cover) {
  if (!g || g->size == 0 || !g->edges) return true;
  for (unsigned v = 0; v < g->size; v++) {
    if (cover[v] < -0.001 || cover[v] > 1.001) return false;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && cover[v] + cover[e->destination] < 0.999)
        return false;
  }
  return true;
}

bool isSubGraph(const Graph *g1, const Graph *g2) {
  if (!is_valid(g1) || !is_valid(g2) || g1->size > g2->size) return false;
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next)
      if (count_matching_weighted_edges(g1, v, e->destination, e->weight) > count_matching_weighted_edges(g2, v, e->destination, e->weight))
        return false;
  return true;
}

bool isSpanningDirectedTree(const Graph *g1, const Graph *g2) {
  return g1 && g2 && g1->size == g2->size && g1->size > 0 && count_directed_edges(g1) == g1->size - 1 &&
    isWeaklyConnected(g1) && isSubGraph(g1, g2);
}

static bool is_spanning_undirected_tree_check(const Graph *g, unsigned u, unsigned parent, bool *visited, unsigned *count) {
  visited[u] = true;
  (*count)++;
  for (Edge *e = g->edges[u]; e; e = e->next) {
    unsigned v = e->destination;
    if (!visited[v]) {
      if (!is_spanning_undirected_tree_check(g, v, u, visited, count)) return false;
    } else if (v != parent) {
      return false;
    }
  }
  return true;
}

bool is_spanning_undirected_tree(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2 || !g1->edges || !g2->edges || g1->size != g2->size) return false;
  unsigned vertices = g1->size;
  if (vertices == 0) return false;
  unsigned edges = 0;
  for (unsigned u = 0; u < vertices; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (v >= vertices) return false;
      if (!has_directed_edge(g2, u, v)) return false;
      if (!has_directed_edge(g1, v, u)) return false;
      edges++;
    }
  if (edges != 2 * (vertices - 1)) return false;
  bool *visited = calloc(vertices, sizeof(bool));
  if (!visited) return false;
  unsigned count = 0;
  bool is_tree = is_spanning_undirected_tree_check(g1, 0, vertices, visited, &count);
  bool result = is_tree && count == vertices;
  free(visited);
  return result;
}

static bool isIsomorphicRecursive(const Graph *g1, const Graph *g2, unsigned v1, unsigned *mapping, bool *used) {
  for (unsigned u = 0; u < v1; u++)
    for (const Edge *e = g1->edges[u]; e; e = e->next)
      if (e->destination < v1 && (u == v1 - 1 || e->destination == v1 - 1)) {
        unsigned count1 = count_matching_weighted_edges(g1, u, e->destination, e->weight);
        unsigned count2 = count_matching_weighted_edges(g2, mapping[u], mapping[e->destination], e->weight);
        if (count1 != count2) return false;
      }
  if (v1 == g1->size) return true;
  for (unsigned v2 = 0; v2 < g2->size; v2++)
    if (!used[v2]) {
      mapping[v1] = v2;
      used[v2] = true;
      if (isIsomorphicRecursive(g1, g2, v1 + 1, mapping, used)) return true;
      used[v2] = false;
    }
  return false;
}

bool isIsomorphic(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2 || g1->size != g2->size) return false;
  if (g1->size == 0) return true;
  if (!g1->edges || !g2->edges) return false;
  if (count_directed_edges(g1) != count_directed_edges(g2)) return false;
  unsigned mapping[g1->size] = {};
  bool used[g1->size] = {};
  return isIsomorphicRecursive(g1, g2, 0, mapping, used);
}

bool is_isomorphism(const Graph *g1, const Graph *g2, const unsigned *mapping) {
  if (!is_valid(g1) || !is_valid(g2) || (g1->size > 0 && !mapping)) return false;
  if (g1->size != g2->size) return false;
  if (count_directed_edges(g1) != count_directed_edges(g2)) return false;
  for (unsigned v = 0; v < g1->size; v++)
    if (mapping[v] >= g1->size) return false;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g1->size; v++)
      if (u != v && mapping[u] == mapping[v])
        return false;
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next) {
      unsigned m = count_matching_weighted_edges(g1, v, e->destination, e->weight);
      unsigned n = count_matching_weighted_edges(g2, mapping[v], mapping[e->destination], e->weight);
      if (m != n) return false;
    }
  return true;
}



[[nodiscard]] bool *graphCenter(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double *eccentricity = malloc(g->size * sizeof(double));
  bool *center = calloc(g->size, sizeof(bool));
  if (!eccentricity || !center) {
    free(eccentricity);
    free(center);
    return nullptr;
  }
  double radius = INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    eccentricity[v] = calculateWeightedEccentricity(g, v);
    if (eccentricity[v] < radius) radius = eccentricity[v];
  }
  if (radius == INFINITY) {
    free(eccentricity);
    free(center);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (eccentricity[v] == radius)
      center[v] = true;
  free(eccentricity);
  return center;
}

[[nodiscard]] bool *graphPeriphery(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double *eccentricity = malloc(g->size * sizeof(double));
  bool *periphery = calloc(g->size, sizeof(bool));
  if (!eccentricity || !periphery) {
    free(eccentricity);
    free(periphery);
    return nullptr;
  }
  double diameter = -INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    eccentricity[v] = calculateWeightedEccentricity(g, v);
    if (eccentricity[v] != INFINITY && eccentricity[v] > diameter) diameter = eccentricity[v];
  }
  if (diameter == -INFINITY) {
    free(eccentricity);
    free(periphery);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (eccentricity[v] == diameter)
      periphery[v] = true;
  free(eccentricity);
  return periphery;
}

static void findArticulationPointsDfs(
  const Graph *g, unsigned u, unsigned parent, unsigned *timer, unsigned *discovery, unsigned *low, bool *articulations)
{
  discovery[u] = low[u] = ++(*timer);
  unsigned children = 0;
  for (Edge *e = g->edges[u]; e; e = e->next) {
    if (e->destination >= g->size || e->destination == parent) continue;
    if (discovery[e->destination] > 0) {
      low[u] = unsignedMinimum(low[u], discovery[e->destination]);
    } else {
      children++;
      findArticulationPointsDfs(g, e->destination, u, timer, discovery, low, articulations);
      low[u] = unsignedMinimum(low[u], low[e->destination]);
      if (parent != u && low[e->destination] >= discovery[u]) articulations[u] = true;
    }
  }
  if (parent == u && children > 1) articulations[u] = true;
}

[[nodiscard]] bool *findArticulationPoints(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  bool *articulations = calloc(g->size, sizeof(bool));
  if (!articulations) return nullptr;
  unsigned discovery[g->size] = {};
  unsigned low[g->size] = {};
  unsigned timer = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (discovery[v] == 0)
      findArticulationPointsDfs(g, v, v, &timer, discovery, low, articulations);
  return articulations;
}

static void find_maximum_clique_recursive(
  const Graph *g, unsigned v, bool *current, unsigned currentSize, bool *maximum, unsigned *maximumSize)
{
  if (v >= g->size) {
    if (currentSize > *maximumSize) {
      *maximumSize = currentSize;
      for (unsigned u = 0; u < g->size; u++) maximum[u] = current[u];
    }
    return;
  }
  current[v] = true;
  if (is_clique(g, current))
    find_maximum_clique_recursive(g, v + 1, current, currentSize + 1, maximum, maximumSize);
  current[v] = false;
  find_maximum_clique_recursive(g, v + 1, current, currentSize, maximum, maximumSize);
}

[[nodiscard]] bool *find_maximum_clique(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  bool *maximum = calloc(g->size, sizeof(bool));
  if (!maximum) return nullptr;
  bool current[g->size] = {};
  unsigned size = 0;
  find_maximum_clique_recursive(g, 0, current, 0, maximum, &size);
  return maximum;
}

[[nodiscard]] bool *findApproximatedMaximumClique(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *clique = calloc(g->size, sizeof(bool));
  if (!clique) return nullptr;
  bool adjacent[g->size][g->size] = {};
  unsigned degrees[g->size] = {};
  unsigned vertices[g->size];
  for (unsigned v = 0; v < g->size; v++) {
    vertices[v] = v;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        degrees[v]++;
        adjacent[v][e->destination] = true;
      }
  }
  for (unsigned i = 0; i < g->size; i++)
    for (unsigned j = i + 1; j < g->size; j++)
      if (degrees[vertices[i]] < degrees[vertices[j]]) {
        unsigned temporary = vertices[i];
        vertices[i] = vertices[j];
        vertices[j] = temporary;
      }
  for (unsigned i = 0; i < g->size; i++) {
    bool can_add = true;
    for (unsigned v = 0; v < g->size; v++)
      if (clique[v] && (!adjacent[vertices[i]][v] || !adjacent[v][vertices[i]])) {
        can_add = false;
        break;
      }
    if (can_add) clique[vertices[i]] = true;
  }
  return clique;
}

[[nodiscard]] bool *getIsolatedVertices(const Graph *g) {
  if (!g) return nullptr;
  unsigned *in = getInDegrees(g);
  bool *isolated = calloc(g->size, sizeof(bool));
  if (!in || !isolated) {
    free(in);
    free(isolated);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) isolated[v] = in[v] == 0 && get_out_degree(g, v) == 0;
  free(in);
  return isolated;
}

[[nodiscard]] bool *getSources(const Graph *g) {
  if (!g) return nullptr;
  unsigned *in = getInDegrees(g);
  bool *sources = calloc(g->size, sizeof(bool));
  if (!in || !sources) {
    free(in);
    free(sources);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) sources[v] = in[v] == 0 && get_out_degree(g, v) > 0;
  free(in);
  return sources;
}

[[nodiscard]] bool *getSinks(const Graph *g) {
  if (!g) return nullptr;
  unsigned *in = getInDegrees(g);
  bool *sinks = calloc(g->size, sizeof(bool));
  if (!in || !sinks) {
    free(in);
    free(sinks);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) sinks[v] = in[v] > 0 && get_out_degree(g, v) == 0;
  free(in);
  return sinks;
}

[[nodiscard]] bool *findMinimumVertexCover(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;
  bool current[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) best[v] = true;
  unsigned bestCount = g->size;
  while (true) {
    unsigned currentCount = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (current[v])
        currentCount++;
    if (currentCount < bestCount) {
      bool isCover = true;
      for (unsigned u = 0; u < g->size && isCover; u++)
        for (Edge *e = g->edges[u]; e && isCover; e = e->next)
          if (!current[u] && !current[e->destination])
            isCover = false;
      if (isCover) {
        bestCount = currentCount;
        for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
      }
    }
    unsigned v = 0;
    while (v < g->size && current[v]) {
      current[v] = false;
      v++;
    }
    if (v < g->size) current[v] = true; else break;
  }
  return best;
}

[[nodiscard]] bool *findApproximatedMinimumVertexCover(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *cover = calloc(g->size, sizeof(bool));
  if (!cover) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (!cover[v])
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && !cover[e->destination]) {
          cover[v] = true;
          cover[e->destination] = true;
          break;
        }
  return cover;
}

[[nodiscard]] bool *getSelfLoops(const Graph *g) {
  if (!g) return nullptr;
  bool *loops = calloc(g->size, sizeof(bool));
  if (!loops) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == v)
        loops[v] = true;
  return loops;
}

[[nodiscard]] bool *findMaximalIndependentSet(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *degrees = malloc(g->size * sizeof(unsigned));
  bool *removed = getSelfLoops(g);
  bool *independent = calloc(g->size, sizeof(bool));
  if (!degrees || !removed || !independent) {
    free(degrees); free(removed); free(independent);
    return nullptr;
  }
  while (true) {
    for (unsigned v = 0; v < g->size; v++)
      degrees[v] = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (!removed[v])
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size && !removed[e->destination]) {
            degrees[v]++;
            degrees[e->destination]++;
          }
    unsigned minimumDegree = UINT_MAX;
    unsigned minimumVertex = UINT_MAX;
    for (unsigned v = 0; v < g->size; v++)
      if (!removed[v] && degrees[v] < minimumDegree) {
        minimumDegree = degrees[v];
        minimumVertex = v;
      }
    if (minimumVertex == UINT_MAX) break;
    independent[minimumVertex] = true;
    removed[minimumVertex] = true;
    for (Edge *e = g->edges[minimumVertex]; e; e = e->next)
      if (e->destination < g->size)
        removed[e->destination] = true;
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination == minimumVertex)
          removed[v] = true;
  }
  free(degrees);
  free(removed);
  return independent;
}

static void searchForMaximumIndependentSet(
  const Graph *g, unsigned v, bool *current, unsigned currentCount, bool *maximum, unsigned *maximumCount)
{
  if (v >= g->size) {
    if (currentCount > *maximumCount) {
      *maximumCount = currentCount;
      for (unsigned u = 0; u < g->size; u++) maximum[u] = current[u];
    }
    return;
  }
  bool includable = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if ((e->destination < g->size && current[e->destination]) || e->destination == v)
      includable = false;
  for (unsigned u = 0; u < v; u++)
    if (current[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination == v)
          includable = false;
  if (includable) {
    current[v] = true;
    searchForMaximumIndependentSet(g, v + 1, current, currentCount + 1, maximum, maximumCount);
    current[v] = false;
  }
  searchForMaximumIndependentSet(g, v + 1, current, currentCount, maximum, maximumCount);
}

[[nodiscard]] bool *findMaximumIndependentSet(const Graph *g) {
  if (!g || !g->edges || g->size == 0) return nullptr;
  bool *current = malloc(g->size * sizeof(bool));
  bool *maximum = malloc(g->size * sizeof(bool));
  if (!current || !maximum) {
    free(current);
    free(maximum);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) current[v] = maximum[v] = false;
  unsigned maximumCount = 0;
  searchForMaximumIndependentSet(g, 0, current, 0, maximum, &maximumCount);
  free(current);
  return maximum;
}

static void find_feedback_vertex_set_recursive(const Graph *g, unsigned v, bool *kept, unsigned size, bool *best, unsigned *bound)
{
  if (size >= *bound) return;
  if (v >= g->size) {
    if (!is_subgraph_cyclic(g, kept)) {
      for (unsigned u = 0; u < g->size; u++) best[u] = !kept[u];
      *bound = size;
    }
    return;
  }
  kept[v] = true;
  find_feedback_vertex_set_recursive(g, v + 1, kept, size, best, bound);
  kept[v] = false;
  find_feedback_vertex_set_recursive(g, v + 1, kept, size + 1, best, bound);
}

bool *find_feedback_vertex_set(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  bool *best = calloc(g->size, sizeof(bool));
  if (!best) return nullptr;
  bool kept[g->size] = {};
  unsigned bound = -1;
  find_feedback_vertex_set_recursive(g, 0, kept, 0, best, &bound);
  return best;
}

[[nodiscard]] bool *findVertexCut(const Graph *g) {
  if (!g || g->size <= 1) return nullptr;
  unsigned global = calculate_vertex_connectivity(g);
  if (global >= g->size - 1) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (u == v || has_directed_edge(g, u, v)) continue;
      unsigned local = calculate_local_vertex_connectivity(g, u, v);
      if (local == global) return getLocalVertexCut(g, u, v);
    }
  return nullptr;
}

static void minimum_dominating_set_search(
  const Graph *g, unsigned v, bool current[], unsigned current_count, bool best[], unsigned *best_count)
{
  if (current_count >= *best_count) return;
  if (v == g->size) {
    if (is_dominating_set(g, current)) {
      *best_count = current_count;
      for (unsigned u = 0; u < g->size; u++) best[u] = current[u];
    }
    return;
  }
  current[v] = true;
  minimum_dominating_set_search(g, v + 1, current, current_count + 1, best, best_count);
  current[v] = false;
  minimum_dominating_set_search(g, v + 1, current, current_count, best, best_count);
}

[[nodiscard]] bool *find_minimum_dominating_set(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;
  bool current[g->size];
  unsigned best_count = g->size + 1;
  minimum_dominating_set_search(g, 0, current, 0, best, &best_count);
  if (best_count > g->size) {
    free(best);
    return nullptr;
  }
  return best;
}

static void find_total_dominating_set_search(
  const Graph *g, unsigned v, bool current[], unsigned current_count, bool best[], unsigned *best_count)
{
  if (current_count >= *best_count) return;
  if (v == g->size) {
    if (is_total_dominating_set(g, current)) {
      *best_count = current_count;
      for (unsigned u = 0; u < g->size; u++) best[u] = current[u];
    }
    return;
  }
  current[v] = true;
  find_total_dominating_set_search(g, v + 1, current, current_count + 1, best, best_count);
  current[v] = false;
  find_total_dominating_set_search(g, v + 1, current, current_count, best, best_count);
}

[[nodiscard]] bool *find_total_dominating_set(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;
  bool current[g->size];
  unsigned best_count = g->size + 1;
  find_total_dominating_set_search(g, 0, current, 0, best, &best_count);
  if (best_count > g->size) {
    free(best);
    return nullptr;
  }
  return best;
}

static void find_connected_dominating_set_search(
  const Graph *g, unsigned v, bool current[g->size], unsigned current_size, bool *best, unsigned *best_size)
{
  if (current_size >= *best_size) return;
  if (v == g->size) {
    if (is_dominating_set(g, current) && is_connected_subset(g, current)) {
      *best_size = current_size;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
    return;
  }
  current[v] = true;
  find_connected_dominating_set_search(g, v + 1, current, current_size + 1, best, best_size);
  current[v] = false;
  find_connected_dominating_set_search(g, v + 1, current, current_size, best, best_size);
}

[[nodiscard]] bool *find_connected_dominating_set(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;
  bool current[g->size];
  unsigned best_size = g->size + 1;
  find_connected_dominating_set_search(g, 0, current, 0, best, &best_size);
  if (best_size > g->size) {
    free(best);
    return nullptr;
  }
  return best;
}

[[nodiscard]] bool *findCriticalNodesAttack(const Graph *g, unsigned k) {
  if (!g || !g->edges || k > g->size) return nullptr;
  bool *visited = malloc(g->size * sizeof(bool));
  unsigned *stack = malloc(g->size * sizeof(unsigned));
  bool *removed = calloc(g->size, sizeof(bool));
  if (!removed || !visited || !stack) {
    free(visited);
    free(stack);
    free(removed);
    return nullptr;
  }
  for (unsigned step = 0; step < k; step++) {
    unsigned best_node = 0;
    unsigned max_components = 0;
    bool found = false;
    for (unsigned u = 0; u < g->size; u++) {
      if (removed[u]) continue;
      removed[u] = true;
      for (unsigned v = 0; v < g->size; v++) visited[v] = false;
      unsigned components = 0;
      for (unsigned start = 0; start < g->size; start++) {
        if (removed[start] || visited[start]) continue;
        components++;
        unsigned top = 0;
        stack[top++] = start;
        visited[start] = true;
        while (top > 0)
          for (Edge *e = g->edges[stack[--top]]; e; e = e->next) {
            unsigned v = e->destination;
            if (v < g->size && !removed[v] && !visited[v]) {
              visited[v] = true;
              stack[top++] = v;
            }
          }
      }
      removed[u] = false;
      if (!found || components > max_components) {
        max_components = components;
        best_node = u;
        found = true;
      }
    }
    if (found) removed[best_node] = true;
  }
  free(visited);
  free(stack);
  return removed;
}

[[nodiscard]] bool *getInNeighbors(const Graph *g, unsigned v) {
  if (!g || !g->edges) return nullptr;
  bool *neighbors = calloc(g->size, sizeof(bool));
  if (!neighbors) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination == v)
        neighbors[u] = true;
  return neighbors;
}

[[nodiscard]] bool *getOutNeighbors(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *neighbors = calloc(g->size, sizeof(bool));
  if (!neighbors) return nullptr;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size)
      neighbors[e->destination] = true;
  return neighbors;
}

[[nodiscard]] bool *getVerticesReachableFrom(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *reach = calloc(g->size, sizeof(bool));
  if (!reach) return nullptr;
  unsigned stack[g->size];
  unsigned top = 0;
  stack[top++] = v;
  reach[v] = true;
  while (top > 0)
    for (Edge *e = g->edges[stack[--top]]; e; e = e->next)
      if (e->destination < g->size && !reach[e->destination]) {
        reach[e->destination] = true;
        stack[top++] = e->destination;
      }
  return reach;
}

[[nodiscard]] bool *getVerticesThatCanReach(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *reach = calloc(g->size, sizeof(bool));
  if (!reach) return nullptr;
  unsigned stack[g->size];
  unsigned top = 0;
  stack[top++] = v;
  reach[v] = true;
  while (top > 0) {
    unsigned u = stack[--top];
    for (unsigned w = 0; w < g->size; w++)
      if (!reach[w])
        for (Edge *e = g->edges[w]; e; e = e->next)
          if (e->destination == u) {
            reach[w] = true;
            stack[top++] = w;
            break;
          }
  }
  return reach;
}

[[nodiscard]] bool *getCommonNeighbors(const Graph *g, unsigned u, unsigned v) {
  bool *s1 = getOutNeighbors(g, u);
  bool *s2 = getOutNeighbors(g, v);
  if (!g || !s1 || !s2) {
    free(s1);
    free(s2);
    return nullptr;
  }
  for (unsigned w = 0; w < g->size; w++) s1[w] = s1[w] && s2[w];
  free(s2);
  return s1;
}

static bool findAugmentingPath(unsigned u, unsigned v, unsigned n, unsigned capacity[n][n], bool visited[n]) {
  if (u == v) return true;
  visited[u] = true;
  for (unsigned w = 0; w < n; w++)
    if (!visited[w] && capacity[u][w] > 0 && findAugmentingPath(w, v, n, capacity, visited)) {
      capacity[u][w]--;
      capacity[w][u]++;
      return true;
    }
  return false;
}

static void findReachableVertices(unsigned u, unsigned n, unsigned capacity[n][n], bool visited[n]) {
  visited[u] = true;
  for (unsigned v = 0; v < n; v++)
    if (!visited[v] && capacity[u][v] > 0)
      findReachableVertices(v, n, capacity, visited);
}

[[nodiscard]] bool *getLocalVertexCut(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v || has_directed_edge(g, u, v)) return nullptr;
  unsigned capacity[2 * g->size][2 * g->size] = {};
  bool visited[2 * g->size] = {};
  for (unsigned w = 0; w < g->size; w++) capacity[2 * w][2 * w + 1] = 1;
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        capacity[2 * w + 1][2 * e->destination] = g->size + 1;
  while (true) {
    for (unsigned i = 0; i < 2 * g->size; i++) visited[i] = false;
    if (!findAugmentingPath(2 * u + 1, 2 * v, 2 * g->size, capacity, visited)) break;
  }
  for (unsigned i = 0; i < 2 * g->size; i++) visited[i] = false;
  findReachableVertices(2 * u + 1, 2 * g->size, capacity, visited);
  bool *cut = calloc(g->size, sizeof(bool));
  if (!cut) return nullptr;
  for (unsigned w = 0; w < g->size; w++)
    if (w != u && w != v && visited[2 * w] && !visited[2 * w + 1])
      cut[w] = true;
  return cut;
}



[[nodiscard]] bool **createAdjacencyMatrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  bool **adjacency = allocateFalseMatrix(g->size, g->size);
  if (!adjacency) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        adjacency[u][e->destination] = true;
  return adjacency;
}

[[nodiscard]] bool **findEdgeCut(const Graph *g) {
  if (!g || !g->edges || g->size <= 1) return nullptr;
  unsigned minimum = UINT_MAX;
  unsigned source = 0;
  unsigned sink = 1;
  for (unsigned v = 1; v < g->size; v++) {
    unsigned flow = calculateLocalEdgeConnectivity(g, 0, v);
    if (flow < minimum) {
      minimum = flow;
      source = 0;
      sink = v;
    }
    flow = calculateLocalEdgeConnectivity(g, v, 0);
    if (flow < minimum) {
      minimum = flow;
      source = v;
      sink = 0;
    }
  }
  return findLocalEdgeCut(g, source, sink);
}

[[nodiscard]] bool **findLocalEdgeCut(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return nullptr;
  bool **cut = allocateFalseMatrix(g->size, g->size);
  if (!cut) return nullptr;
  unsigned residual[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (const Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        residual[w][e->destination]++;
  while (true) {
    bool visited[g->size] = {};
    if (!findAugmentingPath(u, v, g->size, residual, visited)) break;
  }
  bool reachable[g->size] = {};
  findReachableVertices(u, g->size, residual, reachable);
  for (unsigned w = 0; w < g->size; w++)
    if (reachable[w])
      for (const Edge *e = g->edges[w]; e; e = e->next)
        if (e->destination < g->size && !reachable[e->destination])
          cut[w][e->destination] = true;
  return cut;
}



static void find_roman_dominating_set_search(
  const Graph *g, unsigned v, char current[g->size], unsigned current_cost, char *best, unsigned *best_cost)
{
  if (current_cost >= *best_cost) return;
  if (v == g->size) {
    if (is_roman_dominating_set(g, current)) {
      *best_cost = current_cost;
      for (unsigned u = 0; u < g->size; u++) best[u] = current[u];
    }
    return;
  }
  current[v] = 0;
  find_roman_dominating_set_search(g, v + 1, current, current_cost, best, best_cost);
  current[v] = 1;
  find_roman_dominating_set_search(g, v + 1, current, current_cost + 1, best, best_cost);
  current[v] = 2;
  find_roman_dominating_set_search(g, v + 1, current, current_cost + 2, best, best_cost);
}

[[nodiscard]] char *find_roman_dominating_set(const Graph *g) {
  if (!g) return nullptr;
  char *best = calloc(g->size, sizeof(char));
  if (!best) return nullptr;
  char current[g->size] = {};
  unsigned best_cost = 2 * g->size + 1;
  find_roman_dominating_set_search(g, 0, current, 0, best, &best_cost);
  return best;
}

[[nodiscard]] char *graph_to_string(const Graph *g) {
  typedef struct {
    unsigned source;
    const Edge *edge;
  } FlatEdge;
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      total_edges++;
  FlatEdge edges[total_edges + 1];
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      edges[i++] = (FlatEdge){ .source = v, .edge = e };
  for (unsigned j = 0; j < total_edges; j++)
    for (unsigned k = j + 1; k < total_edges; k++) {
      bool swap_needed = false;
      if (edges[j].source != edges[k].source) {
        swap_needed = edges[j].source > edges[k].source;
      } else if (edges[j].edge->destination != edges[k].edge->destination) {
        swap_needed = edges[j].edge->destination > edges[k].edge->destination;
      } else {
        swap_needed = edges[j].edge->weight > edges[k].edge->weight;
      }
      if (swap_needed) {
        FlatEdge swap = edges[j];
        edges[j] = edges[k];
        edges[k] = swap;
      }
    }
  size_t length = 3;
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    length += snprintf(nullptr, 0, format, edges[j].source, edges[j].edge->destination, edges[j].edge->weight);
  }
  char *string = malloc(length);
  if (!string) return nullptr;
  char *cursor = string;
  cursor += sprintf(cursor, "{");
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    cursor += sprintf(cursor, format, edges[j].source, edges[j].edge->destination, edges[j].edge->weight);
  }
  sprintf(cursor, "}");
  return string;
}

static void graph_to_canonical_string_recursive(const Graph *g, unsigned *permutation, unsigned v, char **best) {
  if (v >= g->size) {
    char *current = mapped_graph_to_string(g, permutation);
    if (current && (!(*best) || strcmp(current, *best) < 0)) {
      free(*best);
      *best = current;
    } else {
      free(current);
    }
    return;
  }
  for (unsigned u = v; u < g->size; u++) {
    swap_unsigned(&permutation[v], &permutation[u]);
    graph_to_canonical_string_recursive(g, permutation, v + 1, best);
    swap_unsigned(&permutation[v], &permutation[u]);
  }
}

[[nodiscard]] char *graph_to_canonical_string(const Graph *g) {
  if (!g) return nullptr;
  unsigned permutation[g->size + 1];
  for (unsigned v = 0; v < g->size; v++) permutation[v] = v;
  char *canonical = nullptr;
  graph_to_canonical_string_recursive(g, permutation, 0, &canonical);
  return canonical;
}

[[nodiscard]] char *mapped_graph_to_string(const Graph *g, const unsigned *map) {
  typedef struct {
    unsigned mapped_source;
    unsigned mapped_dest;
    double weight;
  } MappedEdge;
  if (!g || (g->size > 0 && !g->edges) || !map) return nullptr;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && map[v] < g->size && map[e->destination] < g->size)
        total_edges++;
  MappedEdge edges[total_edges + 1];
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        edges[i++] = (MappedEdge){
          .mapped_source = map[v],
          .mapped_dest = map[e->destination],
          .weight = e->weight
        };
  for (unsigned j = 0; j < total_edges; j++)
    for (unsigned k = j + 1; k < total_edges; k++) {
      bool swap_needed = false;
      if (edges[j].mapped_source != edges[k].mapped_source) {
        swap_needed = edges[j].mapped_source > edges[k].mapped_source;
      } else if (edges[j].mapped_dest != edges[k].mapped_dest) {
        swap_needed = edges[j].mapped_dest > edges[k].mapped_dest;
      } else {
        swap_needed = edges[j].weight > edges[k].weight;
      }
      if (swap_needed) {
        MappedEdge swap = edges[j];
        edges[j] = edges[k];
        edges[k] = swap;
      }
    }
  size_t length = 3;
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    length += snprintf(nullptr, 0, format, edges[j].mapped_source, edges[j].mapped_dest, edges[j].weight);
  }
  char *string = malloc(length);
  if (!string) return nullptr;
  char *cursor = string;
  cursor += sprintf(cursor, "{");
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    cursor += sprintf(cursor, format, edges[j].mapped_source, edges[j].mapped_dest, edges[j].weight);
  }
  sprintf(cursor, "}");
  return string;
}



[[nodiscard]] Graph *string_to_graph(const char *string) {
  if (!string) return nullptr;
  const char *cursor1 = string;
  int consumed = 0;
  if (sscanf(cursor1, "{%n", &consumed) != 0 || consumed == 0) return nullptr;
  cursor1 += consumed;
  if (sscanf(cursor1, "}%n", &consumed) == 0 && consumed > 0) {
    cursor1 += consumed;
    if (*cursor1 != '\0') return nullptr;
    return create_graph(0);
  }
  unsigned max_vertex = 0;
  unsigned total_edges = 0;
  const char *cursor2 = cursor1;
  while (true) {
    unsigned u, v;
    double w;
    consumed = 0;
    const char *format = total_edges == 0 ? "(%u, %u, %lf)%n" : ", (%u, %u, %lf)%n";
    if (sscanf(cursor2, format, &u, &v, &w, &consumed) != 3) return nullptr;
    if (u > max_vertex) max_vertex = u;
    if (v > max_vertex) max_vertex = v;
    total_edges++;
    cursor2 += consumed;
    consumed = 0;
    if (sscanf(cursor2, "}%n", &consumed) == 0 && consumed > 0) {
      cursor2 += consumed;
      if (*cursor2 != '\0') return nullptr;
      break;
    }
  }
  Graph *g = create_graph(max_vertex + 1);
  if (!g) return nullptr;
  unsigned edge_index = 0;
  while (edge_index < total_edges) {
    unsigned u, v;
    double w;
    consumed = 0;
    const char *format = edge_index == 0 ? "(%u, %u, %lf)%n" : ", (%u, %u, %lf)%n";
    sscanf(cursor1, format, &u, &v, &w, &consumed);
    add_weighted_directed_edge(g, u, v, w);
    cursor1 += consumed;
    edge_index++;
  }
  return g;
}

[[nodiscard]] Graph *create_graph(unsigned n) {
  Graph *g = malloc(sizeof(Graph));
  Edge **edges = calloc(n, sizeof(Edge *));
  if (!g || (n > 0 && !edges)) {
    free(g);
    free(edges);
    return nullptr;
  }
  g->size = n;
  g->edges = edges;
  return g;
}

[[nodiscard]] Graph *create_directed_path(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_directed_edge(g, v - 1, v);
  return g;
}

[[nodiscard]] Graph *create_undirected_path(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, v - 1, v);
  return g;
}

[[nodiscard]] Graph *createCycle(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 0; v < n; v++) add_undirected_edge(g, v, (v + 1) % n);
  return g;
}

[[nodiscard]] Graph *createStar(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, 0, v);
  return g;
}

[[nodiscard]] Graph *createWheel(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, 0, v);
  for (unsigned v = 2; v < n; v++) add_undirected_edge(g, v - 1, v);
  add_undirected_edge(g, n - 1, 1);
  return g;
}

[[nodiscard]] Graph *createComplete(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      if (u != v)
        add_directed_edge(g, u, v);
  return g;
}

[[nodiscard]] Graph *createRandom(unsigned n, double p, bool directed, bool weighted) {
  if (p < 0 || p > 1) return nullptr;
  Graph *g = create_graph(n);
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = directed ? 0 : u + 1; v < n; v++)
      if (u != v)
        if (rand() / ((double)RAND_MAX + 1) < p) {
          double weight = weighted ? 1 + (rand() / ((double)RAND_MAX + 1)) * 9 : 1;
          if (directed) add_weighted_directed_edge(g, u, v, weight); else add_weighted_undirected_edge(g, u, v, weight);
        }
  return g;
}

[[nodiscard]] Graph *copy_graph(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *copy = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_directed_edge(copy, v, e->destination, e->weight);
  return copy;
}

[[nodiscard]] Graph *createTranspose(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *transpose = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_directed_edge(transpose, e->destination, v, e->weight);
  return transpose;
}

[[nodiscard]] Graph *createUnweighted(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_directed_edge(g2, v, e->destination);
  return g2;
}

[[nodiscard]] Graph *createUndirected(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_undirected_edge(g2, v, e->destination, e->weight);
  return g2;
}

[[nodiscard]] Graph *createComplement(const Graph *g) {
  if (!g) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !has_directed_edge(g, u, v))
        add_directed_edge(g2, u, v);
  return g2;
}

[[nodiscard]] Graph *createDirectedLine(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(count_directed_edges(g));
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *d = g->edges[u]; d; d = d->next) {
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e = g->edges[v]; e; e = e->next) {
          if (d->destination == v)
            add_directed_edge(g2, i, j);
          j++;
        }
      i++;
    }
  return g2;
}

[[nodiscard]] Graph *createUndirectedLine(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(count_undirected_edges(g));
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned uSelf = 0;
    for (Edge *d = g->edges[u]; d; d = d->next) {
      if (u < d->destination || (u == d->destination && uSelf % 2 == 0)) {
        unsigned j = 0;
        for (unsigned v = 0; v < g->size; v++) {
          unsigned vSelf = 0;
          for (Edge *e = g->edges[v]; e; e = e->next) {
            if (v < e->destination || (v == e->destination && vSelf % 2 == 0)) {
              if (i < j && (u == v || u == e->destination || d->destination == v || d->destination == e->destination))
                add_undirected_edge(g2, i, j);
              if (i == j && (u == e->destination || d->destination == v))
                add_undirected_edge(g2, i, j);
              j++;
            }
            if (v == e->destination) vSelf++;
          }
        }
        i++;
      }
      if (u == d->destination) uSelf++;
    }
  }
  return g2;
}

[[nodiscard]] Graph *createUnderlying(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v != e->destination && !has_undirected_edge(g2, v, e->destination))
        add_undirected_edge(g2, v, e->destination);
  return g2;
}

[[nodiscard]] Graph *get_minimum_spanning_tree_by_kruskal(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (!tree || g->size == 0) return tree;
  unsigned parents[g->size];
  for (unsigned v = 0; v < g->size; v++) parents[v] = v;
  while (true) {
    unsigned source = 0, target = 0;
    double minimum = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (e->destination >= g->size) continue;
        unsigned root = v;
        while (root != parents[root]) root = parents[root];
        unsigned head = e->destination;
        while (head != parents[head]) head = parents[head];
        if (root != head && e->weight < minimum) {
          source = v;
          target = e->destination;
          minimum = e->weight;
        }
      }
    if (minimum == INFINITY) break;
    unsigned root = source;
    while (root != parents[root]) root = parents[root];
    unsigned head = target;
    while (head != parents[head]) head = parents[head];
    parents[root] = head;
    add_weighted_undirected_edge(tree, source, target, minimum);
  }
  return tree;
}

[[nodiscard]] Graph *get_minimum_spanning_tree_by_prim(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (!tree || g->size == 0) return tree;
  bool visited[g->size] = {};
  visited[0] = true;
  while (true) {
    unsigned source = 0, target = 0;
    double minimum = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      if (visited[v])
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size && !visited[e->destination] && e->weight < minimum) {
            source = v;
            target = e->destination;
            minimum = e->weight;
          }
    if (minimum == INFINITY) break;
    visited[target] = true;
    add_weighted_undirected_edge(tree, source, target, minimum);
  }
  return tree;
}

[[nodiscard]] Graph *create_directed_barycentric_subdivision(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size + count_directed_edges(g));
  unsigned u = g->size;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      add_weighted_directed_edge(g2, v, u, e->weight);
      add_weighted_directed_edge(g2, u, e->destination, e->weight);
      u++;
    }
  return g2;
}

[[nodiscard]] Graph *create_undirected_barycentric_subdivision(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      total++;
  Graph *sub = create_graph(g->size + (total / 2));
  if (!sub) return nullptr;
  unsigned sources[total];
  unsigned targets[total];
  double weights[total];
  bool paired[total] = {};
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      sources[i] = v;
      targets[i] = e->destination;
      weights[i] = e->weight;
      i++;
    }
  unsigned v = g->size;
  for (unsigned i = 0; i < total; i++) {
    if (paired[i]) continue;
    bool found = false;
    for (unsigned j = i + 1; j < total && !found; j++)
      if (!paired[j] && sources[i] == targets[j] && targets[i] == sources[j] && weights[i] == weights[j]) {
        paired[j] = true;
        found = true;
      }
    if (!found) {
      destroy_graph(sub);
      return nullptr;
    }
    add_weighted_undirected_edge(sub, sources[i], v, weights[i]);
    add_weighted_undirected_edge(sub, targets[i], v, weights[i]);
    v++;
  }
  return sub;
}

[[nodiscard]] Graph *createTransitiveClosure(const Graph *g) {
  if (!g) return nullptr;
  Graph *closure = create_graph(g->size);
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && hasPath(g, u, v))
        add_directed_edge(closure, u, v);
  return closure;
}

[[nodiscard]] Graph *findFeedbackArcSet(const Graph *g) {
  if (!g) return nullptr;
  double *weights = calloc(g->size, sizeof(double));
  unsigned *permutation = malloc(g->size * sizeof(unsigned));
  unsigned *position = malloc(g->size * sizeof(unsigned));
  Graph *result = create_graph(g->size);
  if ((g->size > 0 && (!weights || !permutation || !position)) || !result) {
    free(weights);
    free(permutation);
    free(position);
    destroy_graph(result);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        weights[v] += e->weight;
        weights[e->destination] -= e->weight;
      }
  for (unsigned i = 0; i < g->size; i++) permutation[i] = i;
  for (unsigned i = 1; i < g->size; i++) {
    unsigned v = permutation[i], j;
    for (j = i; j > 0 && weights[permutation[j - 1]] < weights[v]; j--) permutation[j] = permutation[j - 1];
    permutation[j] = v;
  }
  for (unsigned i = 0; i < g->size; i++) position[permutation[i]] = i;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && position[v] >= position[e->destination])
        add_weighted_directed_edge(result, v, e->destination, e->weight);
  free(weights);
  free(permutation);
  free(position);
  return result;
}

static void find_undirected_unweighted_feedback_edge_set_dfs(const Graph *g, unsigned v, unsigned parent, bool *visited, Graph *fes) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != parent && e->destination < g->size) {
      if (visited[e->destination]) {
        if (v < e->destination) add_undirected_edge(fes, v, e->destination);
        else if (v == e->destination) add_directed_edge(fes, v, e->destination);
      } else {
        find_undirected_unweighted_feedback_edge_set_dfs(g, e->destination, v, visited, fes);
      }
    }
}

[[nodiscard]] Graph *find_undirected_unweighted_feedback_edge_set(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *fes = create_graph(g->size);
  if (!fes || g->size == 0) return fes;
  bool visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v])
      find_undirected_unweighted_feedback_edge_set_dfs(g, v, g->size, visited, fes);
  return fes;
}

static void createCactusGraphDfs(
  const Graph *g, unsigned v, unsigned discovery[g->size], unsigned parent[g->size], bool taken[g->size][g->size], unsigned *timer)
{
  discovery[v] = ++(*timer);
  for (const Edge *e = g->edges[v]; e; e = e->next) {
    if (e->destination >= g->size || e->destination == parent[v]) continue;
    if (discovery[e->destination] && discovery[e->destination] < discovery[v]) {
      bool free = true;
      for (unsigned u = v; u != e->destination; u = parent[u])
        if (taken[u][parent[u]]) {
          free = false;
          break;
        }
      if (free) {
        taken[v][e->destination] = taken[e->destination][v] = true;
        for (unsigned u = v; u != e->destination; u = parent[u]) taken[u][parent[u]] = taken[parent[u]][u] = true;
      }
    } else if (!discovery[e->destination]) {
      parent[e->destination] = v;
      createCactusGraphDfs(g, e->destination, discovery, parent, taken, timer);
    }
  }
}

[[nodiscard]] Graph *createCactusGraph(const Graph *g) {
  if (!g) return nullptr;
  Graph *cactus = create_graph(g->size);
  if (!cactus) return nullptr;
  if (g->size == 0) return cactus;
  if (!g->edges) return nullptr;
  unsigned discovery[g->size] = {}, parent[g->size], timer = 0;
  bool taken[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++) parent[v] = g->size;
  for (unsigned v = 0; v < g->size; v++)
    if (!discovery[v])
      createCactusGraphDfs(g, v, discovery, parent, taken, &timer);
  for (unsigned u = 0; u < g->size; u++) {
    if (parent[u] != g->size) add_undirected_edge(cactus, u, parent[u]);
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (
        e->destination < g->size && u < e->destination &&
        parent[u] != e->destination && parent[e->destination] != u && taken[u][e->destination]
      ) {
        add_undirected_edge(cactus, u, e->destination);
        taken[u][e->destination] = false;
      }
  }
  return cactus;
}

[[nodiscard]] Graph *createDualGraph(const Graph *g) {
  if (!g) return nullptr;
  if (g->size == 0) return create_graph(0);
  if (!g->edges) return nullptr;
  unsigned total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      total++;
  if (total == 0) return create_graph(1);
  unsigned sources[total];
  unsigned targets[total];
  double weights[total];
  unsigned occurrences[total];
  unsigned faces[total];
  for (unsigned i = 0; i < total; i++) faces[i] = UINT_MAX;
  for (unsigned v = 0, i = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next) {
      unsigned occurrence = 0;
      for (unsigned j = 0; j < i; j++)
        if (sources[j] == v && targets[j] == e->destination && weights[j] == e->weight)
          occurrence++;
      sources[i] = v;
      targets[i] = e->destination;
      weights[i] = e->weight;
      occurrences[i] = occurrence;
      i++;
    }
  unsigned face = 0;
  for (unsigned i = 0; i < total; i++)
    if (faces[i] == UINT_MAX) {
      unsigned current = i;
      while (current != UINT_MAX && faces[current] == UINT_MAX) {
        faces[current] = face;
        unsigned reverse_occurrence = sources[current] == targets[current] ? occurrences[current] ^ 1 : occurrences[current];
        unsigned occurrence = 0;
        unsigned next = UINT_MAX;
        for (unsigned v = 0, j = 0; v < g->size && next == UINT_MAX; v++) {
          unsigned first = j;
          for (const Edge *e = g->edges[v]; e && next == UINT_MAX; e = e->next, j++)
            if (v == targets[current] && e->destination == sources[current] && e->weight == weights[current]) {
              if (occurrence == reverse_occurrence) next = e->next ? j + 1 : first;
              occurrence++;
            }
        }
        current = next;
      }
      face++;
    }
  Graph *dual = create_graph(face);
  for (unsigned i = 0; i < total; i++) {
    unsigned reverse_occurrence = sources[i] == targets[i] ? occurrences[i] ^ 1 : occurrences[i];
    unsigned r = UINT_MAX;
    for (unsigned j = 0; j < total && r == UINT_MAX; j++)
      if (sources[j] == targets[i] && targets[j] == sources[i] && weights[j] == weights[i] && occurrences[j] == reverse_occurrence)
        r = j;
    if (r != UINT_MAX && i < r) add_weighted_undirected_edge(dual, faces[i], faces[r], weights[i]);
  }
  return dual;
}

[[nodiscard]] Graph *createBipartiteDoubleCover(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size * 2);
  if (!g2) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next) {
      add_weighted_directed_edge(g2, v, e->destination + g->size, e->weight);
      add_weighted_directed_edge(g2, v + g->size, e->destination, e->weight);
    }
  return g2;
}

static void createStronglyConnectedComponentsQuotientForward(
  const Graph *g, unsigned v, bool visited[g->size], unsigned stack[g->size], unsigned *top)
{
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && !visited[e->destination])
      createStronglyConnectedComponentsQuotientForward(g, e->destination, visited, stack, top);
  stack[(*top)++] = v;
}

static void createStronglyConnectedComponentsQuotientBackward(
  const Graph *t, unsigned v, bool visited[t->size], unsigned scc, unsigned sccs[t->size])
{
  visited[v] = true;
  sccs[v] = scc;
  for (Edge *e = t->edges[v]; e; e = e->next)
    if (e->destination < t->size && !visited[e->destination])
      createStronglyConnectedComponentsQuotientBackward(t, e->destination, visited, scc, sccs);
}

[[nodiscard]] Graph *createStronglyConnectedComponentsQuotient(const Graph *g) {
  if (!g) return nullptr;
  unsigned n = g->size;
  if (n == 0) return create_graph(0);
  if (!g->edges) return nullptr;
  bool visited[n] = {};
  unsigned stack[n], top = 0;
  for (unsigned v = 0; v < n; v++)
    if (!visited[v])
      createStronglyConnectedComponentsQuotientForward(g, v, visited, stack, &top);
  Graph *transpose = createTranspose(g);
  if (!transpose) return nullptr;
  for (unsigned v = 0; v < n; v++)
    visited[v] = false;
  unsigned count = 0, sccs[n];
  for (unsigned i = n; i > 0; i--)
    if (!visited[stack[i - 1]]) {
      createStronglyConnectedComponentsQuotientBackward(transpose, stack[i - 1], visited, count, sccs);
      count++;
    }
  destroy_graph(transpose);
  Graph *q = create_graph(count);
  if (!q) return nullptr;
  for (unsigned v = 0; v < n; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < n && sccs[v] != sccs[e->destination])
        add_weighted_directed_edge(q, sccs[v], sccs[e->destination], e->weight);
  return q;
}

[[nodiscard]] Graph *createDualHypergraphProjection(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *projection = create_graph(g->size);
  if (!projection) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      for (unsigned w = 0; w < g->size; w++)
        if (u != v && has_directed_edge(g, u, w) && has_directed_edge(g, w, v) && !has_directed_edge(projection, u, v))
          add_directed_edge(projection, u, v);
  return projection;
}

/*
 * A clique graph is the intersection graph of the maximal cliques of a given base graph. For any undirected graph G,
 * its clique graph—commonly denoted as K(G)—is formed by representing each maximal clique of G as a distinct vertex.
 * Two vertices in K(G) are then connected by an edge if and only if their corresponding maximal cliques in G share at
 * least one vertex in common. This mathematical transformation is a central concept in graph theory, especially when
 * exploring iterated clique graphs, written as Kⁿ(G) = K(Kⁿ⁻¹(G)). Depending on the structure of the initial graph,
 * iterating this operation can lead to drastically different structural behaviors: the graph sequence may eventually
 * become periodic (clique periodic), continuously grow in size (clique divergent), or eventually shrink down to a
 * single isolated vertex (clique convergent).
 */

static void find_all_maximal_cliques_recursive(const Graph *g, bool *set, unsigned u, bool ***cliques, unsigned *count) {
  if (u >= g->size) {
    if (!is_maximal_clique(g, set)) return;
    bool **temporary = realloc(*cliques, (*count + 1) * sizeof(bool *));
    if (!temporary) return;
    *cliques = temporary;
    (*cliques)[*count] = malloc(g->size * sizeof(bool));
    if (!(*cliques)[*count]) return;
    for (unsigned v = 0; v < g->size; v++) (*cliques)[*count][v] = set[v];
    (*count)++;
    return;
  }
  set[u] = true;
  find_all_maximal_cliques_recursive(g, set, u + 1, cliques, count);
  set[u] = false;
  find_all_maximal_cliques_recursive(g, set, u + 1, cliques, count);
}

[[nodiscard]] Graph *create_clique_graph(const Graph *g) {
  if (!g) return nullptr;
  if (g->size == 0) return create_graph(0);
  bool set[g->size] = {};
  bool **cliques = nullptr;
  unsigned count = 0;
  find_all_maximal_cliques_recursive(g, set, 0, &cliques, &count);
  Graph *cg = create_graph(count);
  if (!cg) return nullptr;
  for (unsigned i = 0; i < count; i++)
    for (unsigned j = 0; j < count; j++)
      if (i != j) {
        bool share = false;
        for (unsigned v = 0; v < g->size; v++)
          if (cliques[i][v] && cliques[j][v])
            share = true;
        if (share) add_directed_edge(cg, i, j);
      }
  for (unsigned i = 0; i < count; i++) free(cliques[i]);
  free(cliques);
  return cg;
}

/*
 * A Gomory-Hu tree (or cut tree) is a specialized data structure in graph theory that compactly represents the minimum
 * s-t cuts and maximum flow values between all pairs of vertices in an undirected, weighted graph. Instead of
 * computing the maximum flow for all O(n²) pairs independently, which is computationally expensive, the Gomory-Hu tree
 * allows these values to be found using only n - 1 maximum flow computations. The tree is constructed over the same
 * vertex set as the original graph, and it possesses the remarkable property that the weight of the cheapest edge on
 * the unique path between any two vertices u and v in the tree is exactly equal to the maximum flow (or minimum cut
 * capacity) between u and v in the original graph. Furthermore, removing that bottleneck edge from the tree yields a
 * cut that is a valid minimum cut between u and v in the original network, making it an indispensable tool for network
 * reliability analysis, clustering, and solving complex routing problems.
 */

static double st_min_cut(const Graph *g, unsigned s, unsigned t, bool reachable[g->size]) {
  double residual[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        residual[u][e->destination] += e->weight;
  double max_flow = 0;
  unsigned parent[g->size];
  unsigned queue[g->size];
  while (true) {
    for (unsigned u = 0; u < g->size; u++) parent[u] = UINT_MAX;
    parent[s] = s;
    unsigned head = 0, tail = 0;
    queue[tail++] = s;
    while (head < tail) {
      unsigned u = queue[head++];
      for (unsigned v = 0; v < g->size; v++)
        if (parent[v] == UINT_MAX && residual[u][v] > 1e-9) {
          parent[v] = u;
          queue[tail++] = v;
        }
    }
    if (parent[t] == UINT_MAX) break;
    double push = INFINITY;
    for (unsigned v = t; v != s; v = parent[v]) {
      unsigned u = parent[v];
      if (residual[u][v] < push) push = residual[u][v];
    }
    for (unsigned v = t; v != s; v = parent[v]) {
      unsigned u = parent[v];
      residual[u][v] -= push;
      residual[v][u] += push;
    }
    max_flow += push;
  }
  for (unsigned u = 0; u < g->size; u++) reachable[u] = false;
  reachable[s] = true;
  unsigned head = 0, tail = 0;
  queue[tail++] = s;
  while (head < tail) {
    unsigned u = queue[head++];
    for (unsigned v = 0; v < g->size; v++)
      if (!reachable[v] && residual[u][v] > 1e-9) {
        reachable[v] = true;
        queue[tail++] = v;
      }
  }
  return max_flow;
}

[[nodiscard]] Graph *create_gomory_hu_tree(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (g->size == 0 || !tree) return tree;
  unsigned p[g->size] = {};
  double fl[g->size] = {};
  bool reachable[g->size];
  for (unsigned u = 1; u < g->size; u++) {
    unsigned s = u;
    unsigned t = p[u];
    double cut_weight = st_min_cut(g, s, t, reachable);
    fl[u] = cut_weight;
    for (unsigned v = u + 1; v < g->size; v++)
      if (p[v] == t && reachable[v])
        p[v] = s;
  }
  for (unsigned u = 1; u < g->size; u++) add_weighted_undirected_edge(tree, u, p[u], fl[u]);
  return tree;
}

[[nodiscard]] Graph *create_tree_decomposition(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool eliminated[g->size] = {};
  unsigned parent[g->size];
  bool adjacent[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++) parent[u] = g->size;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        adjacent[u][e->destination] = true;
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minimum_degree = g->size + 1;
    unsigned u = g->size;
    for (unsigned v = 0; v < g->size; v++) {
      if (eliminated[v]) continue;
      unsigned degree = 0;
      for (unsigned w = 0; w < g->size; w++)
        if (!eliminated[w] && adjacent[v][w])
          degree++;
      if (degree < minimum_degree) {
        minimum_degree = degree;
        u = v;
      }
    }
    if (u == g->size) break;
    unsigned neighbor_count = 0;
    unsigned neighbors[g->size];
    for (unsigned v = 0; v < g->size; v++)
      if (!eliminated[v] && adjacent[u][v])
        neighbors[neighbor_count++] = v;
    for (unsigned i = 0; i < neighbor_count; i++)
      for (unsigned j = i + 1; j < neighbor_count; j++) {
        adjacent[neighbors[i]][neighbors[j]] = true;
        adjacent[neighbors[j]][neighbors[i]] = true;
      }
    if (neighbor_count > 0) parent[u] = neighbors[0];
    eliminated[u] = true;
  }
  Graph *decomposition = create_graph(g->size);
  if (!decomposition) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    if (parent[u] != g->size)
      add_undirected_edge(decomposition, u, parent[u]);
  return decomposition;
}

[[nodiscard]] Graph *createPower(const Graph *g, unsigned k) {
  if (!g) return nullptr;
  Graph *power = create_graph(g->size);
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && calculate_unweighted_distance(g, u, v) <= k)
        add_directed_edge(power, u, v);
  return power;
}

[[nodiscard]] Graph *createVertexSubgraph(const Graph *g, const bool *set) {
  if (!is_valid(g) || !set) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    if (set[v])
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (set[e->destination])
          add_weighted_directed_edge(g2, v, e->destination, e->weight);
  return g2;
}

[[nodiscard]] Graph *createEdgeSubgraph(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && !g->edges) || !set) return nullptr;
  Graph *g2 = create_graph(g->size);
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (set[i])
        add_weighted_directed_edge(g2, v, e->destination, e->weight);
      i++;
    }
  return g2;
}

[[nodiscard]] Graph *createUnion(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(unsignedMaximum(g1->size, g2->size));
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next)
      if (!has_directed_edge(g3, v, e->destination))
        add_weighted_directed_edge(g3, v, e->destination, e->weight);
  for (unsigned v = 0; v < g2->size; v++)
    for (Edge *e = g2->edges[v]; e; e = e->next)
      if (!has_directed_edge(g3, v, e->destination))
        add_weighted_directed_edge(g3, v, e->destination, e->weight);
  return g3;
}

[[nodiscard]] Graph *createDisjointUnion(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size + g2->size);
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next)
      add_weighted_directed_edge(g3, v, e->destination, e->weight);
  for (unsigned v = 0; v < g2->size; v++)
    for (Edge *e = g2->edges[v]; e; e = e->next)
      add_weighted_directed_edge(g3, g1->size + v, g1->size + e->destination, e->weight);
  return g3;
}

[[nodiscard]] Graph *create_cartesian_product(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      for (Edge *e = g2->edges[v]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, u * g2->size + e->destination, e->weight);
      for (Edge *e = g1->edges[u]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, e->destination * g2->size + v, e->weight);
    }
  return g3;
}

[[nodiscard]] Graph *createTensorProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
          add_weighted_directed_edge(g3, u * g2->size + v, e1->destination * g2->size + e2->destination, e1->weight * e2->weight);
  return g3;
}

[[nodiscard]] Graph *createLexicographicalProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (Edge *e = g2->edges[v]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, u * g2->size + e->destination, e->weight);
  for (unsigned u = 0; u < g1->size; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next)
      for (unsigned v = 0; v < g2->size; v++)
        for (unsigned w = 0; w < g2->size; w++)
          add_weighted_directed_edge(g3, u * g2->size + v, e->destination * g2->size + w, e->weight);
  return g3;
}

[[nodiscard]] Graph *createStrongProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *product = create_graph(g1->size * g2->size);
  if (!product) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
        add_weighted_directed_edge(product, u * g2->size + v, u * g2->size + e2->destination, e2->weight);
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        add_weighted_directed_edge(product, u * g2->size + v, e1->destination * g2->size + v, e1->weight);
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
          add_weighted_directed_edge(product, u * g2->size + v, e1->destination * g2->size + e2->destination, e1->weight * e2->weight);
    }
  return product;
}

[[nodiscard]] Graph *createRootedProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  unsigned n = g1->size;
  if (g2->size > 1) n += g1->size * (g2->size - 1);
  Graph *result = create_graph(n);
  if (!result) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (const Edge *e = g1->edges[u]; e; e = e->next)
      add_weighted_directed_edge(result, u, e->destination, e->weight);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      unsigned mapped_source = (v == 0) ? u : g1->size + u * (g2->size - 1) + (v - 1);
      for (const Edge *e = g2->edges[v]; e; e = e->next) {
        unsigned mapped_destination = (e->destination == 0) ? u : g1->size + u * (g2->size - 1) + (e->destination - 1);
        add_weighted_directed_edge(result, mapped_source, mapped_destination, e->weight);
      }
    }
  return result;
}

[[nodiscard]] Graph *create_modular_product(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2) return nullptr;
  Graph *g = create_graph(g1->size * g2->size);
  if (!g) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (unsigned up = 0; up < g1->size; up++)
        for (unsigned vp = 0; vp < g2->size; vp++)
          if (u != up && v != vp && has_directed_edge(g1, u, up) == has_directed_edge(g2, v, vp))
            add_directed_edge(g, u * g2->size + v, up * g2->size + vp);
  return g;
}



void destroy_graph(Graph *g) {
  if (!g) return;
  if (g->edges)
    for (unsigned v = 0; v < g->size; v++) {
      Edge *e = g->edges[v];
      while (e) {
        Edge *next = e->next;
        free(e);
        e = next;
      }
    }
  free(g->edges);
  free(g);
}

void addVertex(Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return;
  Edge **edges = realloc(g->edges, (g->size + 1) * sizeof(Edge *));
  if (!edges) return;
  g->edges = edges;
  g->edges[g->size] = nullptr;
  g->size = g->size + 1;
}

void deleteSelfLoops(Graph *g) {
  if (!g) return;
  for (unsigned v = 0; v < g->size; v++)
    delete_matching_directed_edges(g, v, v);
}

void deleteInvalidEdges(Graph *g) {
  if (!g || !g->edges) return;
  for (unsigned v = 0; v < g->size; v++) {
    Edge **e = &g->edges[v];
    while (*e)
      if ((*e)->destination >= g->size) {
        Edge *next = (*e)->next;
        free(*e);
        *e = next;
      } else {
        e = &(*e)->next;
      }
  }
}

void printGraph(const Graph *g) {
  printf("{\n");
  if (!g || g->size == 0 || !g->edges) return;
  for (unsigned v = 0; v < g->size; v++)
    if (g->edges[v]) {
      printf("  ");
      for (const Edge *e = g->edges[v]; e; e = e->next) printf("(%u, %u, %lg), ", v, e->destination, e->weight);
      printf("\n");
    }
  printf("}\n");
}

void deleteDirectedEdgeByIndex(Graph *g, unsigned i) {
  if (!g || !g->edges) return;
  unsigned j = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge **e = &g->edges[v]; *e; e = &(*e)->next) {
      if (j == i) {
        Edge *edge = *e;
        *e = edge->next;
        free(edge);
        return;
      }
      j++;
    }
}

void deleteOutgoingEdges(Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return;
  Edge *e = g->edges[v];
  while (e) {
    Edge *next = e->next;
    free(e);
    e = next;
  }
  g->edges[v] = nullptr;
}

void deleteIncomingEdges(Graph *g, unsigned v) {
  if (!g) return;
  for (unsigned u = 0; u < g->size; u++)
    delete_matching_directed_edges(g, u, v);
}

void deleteVertex(Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return;
  deleteIncomingEdges(g, v);
  deleteOutgoingEdges(g, v);
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination > v)
        e->destination--;
  for (unsigned u = v + 1; u < g->size; u++)
    g->edges[u - 1] = g->edges[u];
  g->size--;
}

void add_directed_edge(Graph *g, unsigned u, unsigned v) {
  add_weighted_directed_edge(g, u, v, 1);
}

void add_undirected_edge(Graph *g, unsigned u, unsigned v) {
  add_weighted_undirected_edge(g, u, v, 1);
}

void delete_first_directed_edge(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e) {
    Edge *current = *e;
    if (current->destination == v) {
      *e = current->next;
      free(current);
      return;
    }
    e = &current->next;
  }
}

void delete_first_undirected_edge(Graph *g, unsigned u, unsigned v) {
  delete_first_directed_edge(g, u, v);
  delete_first_directed_edge(g, v, u);
}

void delete_matching_directed_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
    } else {
      e = &(*e)->next;
    }
}

void delete_matching_undirected_edges(Graph *g, unsigned u, unsigned v) {
  delete_matching_directed_edges(g, u, v);
  delete_matching_directed_edges(g, v, u);
}

void transfer_outgoing_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return;
  while (g->edges[v]) {
    Edge *e = g->edges[v];
    g->edges[v] = e->next;
    e->next = g->edges[u];
    g->edges[u] = e;
  }
}

void transfer_incoming_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination == v)
        e->destination = u;
}

void transfer_undirected_edges(Graph *g, unsigned u, unsigned v) {
  transfer_outgoing_edges(g, u, v);
  transfer_incoming_edges(g, u, v);
}

void contract_vertices(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return;
  delete_matching_undirected_edges(g, v, u);
  transfer_undirected_edges(g, u, v);
  for (unsigned w = v + 1; w < g->size; w++) g->edges[w - 1] = g->edges[w];
  g->size--;
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination > v)
        e->destination--;
}

void subdivideEdge(Graph *g, unsigned u, unsigned v) {
  if (!g) return;
  double weight = get_weight(g, u, v);
  delete_first_weighted_directed_edge(g, u, v, weight);
  addVertex(g);
  add_weighted_directed_edge(g, u, g->size - 1, weight / 2);
  add_weighted_directed_edge(g, g->size - 1, v, weight / 2);
}

void add_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size || isnan(weight)) return;
  Edge *e = malloc(sizeof(Edge));
  if (!e) return;
  e->destination = v;
  e->weight = weight;
  e->next = g->edges[u];
  g->edges[u] = e;
}

void add_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight) {
  add_weighted_directed_edge(g, u, v, weight);
  add_weighted_directed_edge(g, v, u, weight);
}

void delete_first_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v && (*e)->weight == weight) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
      break;
    } else {
      e = &(*e)->next;
    }
}

void delete_first_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight) {
  delete_first_weighted_directed_edge(g, u, v, weight);
  delete_first_weighted_directed_edge(g, v, u, weight);
}

void delete_matching_weighted_directed_edges(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v && (*e)->weight == weight) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
    } else {
      e = &(*e)->next;
    }
}

void delete_matching_weighted_undirected_edges(Graph *g, unsigned u, unsigned v, double weight) {
  delete_matching_weighted_directed_edges(g, u, v, weight);
  delete_matching_weighted_directed_edges(g, v, u, weight);
}



unsigned getSize(const Graph *g) {
  if (!g) return 0;
  return g->size;
}

unsigned count_directed_edges(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      n++;
  return n;
}

unsigned count_undirected_edges(const Graph *g) {
  return count_directed_edges(g) / 2;
}

unsigned countSelfLoops(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++) n += countSelfLoopsAtVertex(g, v);
  return n;
}

unsigned countTriangles(const Graph *g) {
  if (!is_valid(g)) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *d = g->edges[v]; d; d = d->next)
      if (d->destination != v)
        for (Edge *e = g->edges[d->destination]; e; e = e->next)
          if (e->destination != v && e->destination != d->destination)
            for (Edge *f = g->edges[e->destination]; f; f = f->next)
              if (f->destination == v)
                n++;
  return n;
}

unsigned count_sources(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool has_incoming[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        has_incoming[e->destination] = true;
  unsigned sources = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!has_incoming[v])
      sources++;
  return sources;
}

unsigned count_sinks(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned sinks = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!g->edges[v])
      sinks++;
  return sinks;
}

unsigned countSourceLeaves(const Graph *g) {
  if (!g) return 0;
  unsigned *in = getInDegrees(g);
  if (!in) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (in[v] == 0 && get_out_degree(g, v) == 1)
      n++;
  free(in);
  return n;
}

unsigned countSinkLeaves(const Graph *g) {
  if (!g) return 0;
  unsigned *in = getInDegrees(g);
  if (!in) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (in[v] == 1 && get_out_degree(g, v) == 0)
      n++;
  free(in);
  return n;
}

unsigned countUndirectedLeaves(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == 1)
      n++;
  return n;
}

unsigned countParallelEdges(const Graph *g) {
  if (!is_valid(g)) return 0;
  bool *seen = calloc(g->size, sizeof(bool));
  if (!seen) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++) {
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (seen[e->destination])
        count++;
      else
        seen[e->destination] = true;
    for (Edge *e = g->edges[v]; e; e = e->next)
      seen[e->destination] = false;
  }
  free(seen);
  return count;
}

unsigned countIsolatedVertices(const Graph *g) {
  if (!g) return 0;
  bool *isolated = getIsolatedVertices(g);
  if (!isolated) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (isolated[v])
      n++;
  free(isolated);
  return n;
}

unsigned countStronglyConnectedComponents(const Graph *g) {
  if (!g || g->size == 0) return 0;
  unsigned *components = getStronglyConnectedComponents(g);
  if (!components) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (components[v] == v)
      count++;
  free(components);
  return count;
}

static void count_components_recursive(const Graph *graph, unsigned vertex, bool *visited) {
  visited[vertex] = true;
  for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
    if (edge->destination < graph->size && !visited[edge->destination])
      count_components_recursive(graph, edge->destination, visited);
}

unsigned count_components(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return 0;
  bool visited[graph->size] = {};
  unsigned components = 0;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (!visited[vertex]) {
      count_components_recursive(graph, vertex, visited);
      components++;
    }
  return components;
}

static void calculate_maximum_component_size_recursive(const Graph *graph, unsigned vertex, bool *visited, unsigned *count)
{
  visited[vertex] = true;
  (*count)++;
  for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
    if (edge->destination < graph->size && !visited[edge->destination])
      calculate_maximum_component_size_recursive(graph, edge->destination, visited, count);
}

unsigned calculate_maximum_component_size(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return 0;
  bool visited[graph->size] = {};
  unsigned maximum = 0;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (!visited[vertex]) {
      unsigned count = 0;
      calculate_maximum_component_size_recursive(graph, vertex, visited, &count);
      if (count > maximum) maximum = count;
    }
  return maximum;
}

unsigned getFirstActiveVertex(const Graph *g) {
  if (g && g->edges)
    for (unsigned v = 0; v < g->size; v++)
      if (g->edges[v])
        return v;
  return UINT_MAX;
}

unsigned calculate_wiener_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned sum = 0;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned distance[g->size];
    for (unsigned v = 0; v < g->size; v++) distance[v] = UINT_MAX;
    distance[u] = 0;
    unsigned queue[g->size];
    unsigned head = 0, tail = 0;
    queue[tail++] = u;
    while (head < tail) {
      unsigned v = queue[head++];
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && distance[e->destination] == UINT_MAX) {
          distance[e->destination] = distance[v] + 1;
          queue[tail++] = e->destination;
        }
    }
    for (unsigned v = 0; v < g->size; v++)
      if (distance[v] < UINT_MAX)
        sum += distance[v];
      else
        return UINT_MAX;
  }
  return sum / 2;
}

unsigned calculate_wiener_polarity_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned pairs = 0;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned distance[g->size];
    for (unsigned v = 0; v < g->size; v++) distance[v] = UINT_MAX;
    distance[u] = 0;
    unsigned queue[g->size];
    unsigned head = 0, tail = 0;
    queue[tail++] = u;
    while (head < tail) {
      unsigned v = queue[head++];
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && distance[e->destination] == UINT_MAX) {
          distance[e->destination] = distance[v] + 1;
          queue[tail++] = e->destination;
        }
    }
    for (unsigned v = 0; v < g->size; v++)
      if (distance[v] == 3)
        pairs++;
  }
  return pairs / 2;
}

/*
 * The Hosoya index, also known as the Z-index, is a fundamental topological descriptor in chemical graph theory that
 * quantifies the structural complexity of a molecule by counting its total number of matchings. Introduced by Japanese
 * chemist Haruo Hosoya in 1971, this graph-theoretical invariant is defined for a given molecular graph as the sum of
 * all its non-adjacent edge combinations, including the empty set which counts as one. In practical terms, it
 * enumerates the ways to select sets of bonds in a molecule such that no two bonds in a set share a common atom. For
 * acyclic graphs, like the carbon skeletons of saturated alkanes, the Hosoya index directly correlates with the
 * coefficients of the graph's characteristic polynomial, acting as a bridge between structural topology and quantum
 * chemistry. The index possesses a fascinating mathematical connection to classical integer sequences; for instance,
 * the Hosoya indices of linear path graphs correspond to the Fibonacci sequence, while those of monocyclic ring graphs
 * relate to Lucas numbers. In quantitative structure-property relationship (QSPR) models, the Hosoya index serves as a
 * powerful molecular descriptor, showing strong correlations with physical and thermodynamic properties such as
 * boiling points, heats of formation, entropy, and chromatographic retention indices. By translating the visual
 * geometry of a chemical structure into a single, robust mathematical value, Hosoya’s invention has remained a
 * cornerstone for evaluating structural isomerism and predicting physicochemical behavior without the need for
 * intensive laboratory synthesis.
 */

static unsigned calculate_hosoya_index_recursive(const Graph *g, unsigned u, Edge *e, bool visited[g->size]) {
  if (!e) {
    if (u + 1 >= g->size) return 1;
    return calculate_hosoya_index_recursive(g, u + 1, g->edges[u + 1], visited);
  }
  unsigned total = calculate_hosoya_index_recursive(g, u, e->next, visited);
  if (u < e->destination && e->destination < g->size && !visited[u] && !visited[e->destination]) {
    visited[u] = visited[e->destination] = true;
    total += calculate_hosoya_index_recursive(g, u, e->next, visited);
    visited[u] = visited[e->destination] = false;
  }
  return total;
}

unsigned calculate_hosoya_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 1;
  bool visited[g->size] = {};
  return calculate_hosoya_index_recursive(g, 0, g->edges[0], visited);
}

unsigned countInvalidEdges(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        n++;
  return n;
}

unsigned calculateDirectedUnweightedGirth(const Graph *g) {
  if (!g || !g->edges) return UINT_MAX;
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  unsigned *distances = malloc(g->size * sizeof(unsigned));
  if (!queue || !distances) {
    free(queue);
    free(distances);
    return UINT_MAX;
  }
  unsigned minimum = UINT_MAX;
  for (unsigned start = 0; start < g->size; start++) {
    for (unsigned v = 0; v < g->size; v++) distances[v] = UINT_MAX;
    distances[start] = 0;
    unsigned head = 0, tail = 0;
    queue[tail++] = start;
    while (head < tail) {
      unsigned v = queue[head++];
      for (const Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination == start) {
          if (distances[v] + 1 < minimum) minimum = distances[v] + 1;
        } else if (e->destination < g->size && distances[e->destination] == UINT_MAX) {
          distances[e->destination] = distances[v] + 1;
          queue[tail++] = e->destination;
        }
    }
  }
  free(queue);
  free(distances);
  return minimum;
}

unsigned calculateUndirectedUnweightedGirth(const Graph *g) {
  if (!g || !g->edges) return UINT_MAX;
  unsigned *distances = malloc(g->size * sizeof(unsigned));
  unsigned *parent = malloc(g->size * sizeof(unsigned));
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  if (!distances || !parent || !queue) {
    free(distances);
    free(parent);
    free(queue);
    return UINT_MAX;
  }
  unsigned minimum = UINT_MAX;
  for (unsigned start = 0; start < g->size; start++) {
    for (unsigned v = 0; v < g->size; v++) distances[v] = parent[v] = UINT_MAX;
    distances[start] = 0;
    unsigned head = 0, tail = 0;
    queue[tail++] = start;
    while (head < tail) {
      unsigned v = queue[head++];
      for (const Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size) {
          if (distances[e->destination] == UINT_MAX) {
            distances[e->destination] = distances[v] + 1;
            parent[e->destination] = v;
            queue[tail++] = e->destination;
          } else if (e->destination != parent[v]) {
            unsigned length = distances[v] + distances[e->destination] + 1;
            if (length < minimum) minimum = length;
          }
        }
    }
  }
  free(distances);
  free(parent);
  free(queue);
  return minimum;
}

unsigned calculateUnweightedRadius(const Graph *g) {
  if (!g) return UINT_MAX;
  unsigned radius = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned eccentricity = calculateUnweightedEccentricity(g, v);
    if (eccentricity < radius)
      radius = eccentricity;
  }
  return radius;
}

unsigned calculateUnweightedDiameter(const Graph *g) {
  if (!g) return 0;
  unsigned diameter = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned eccentricity = calculateUnweightedEccentricity(g, v);
    if (eccentricity > diameter)
      diameter = eccentricity;
  }
  return diameter;
}

unsigned calculateMinimumVertexCut(const Graph *g) {
  if (!g || g->size < 2) return 0;
  bool **adjacent = createAdjacencyMatrix(g);
  Graph *net = create_graph(2 * g->size);
  if (!adjacent || !net) {
    freeBooleanMatrix(adjacent, g->size);
    destroy_graph(net);
    return 0;
  }
  for (unsigned v = 0; v < g->size; v++) add_weighted_directed_edge(net, v, v + g->size, 1);
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (v != e->destination)
        add_weighted_directed_edge(net, v + g->size, e->destination, INFINITY);
  double minimum = g->size - 1;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (u == v || adjacent[u][v]) continue;
      double flow = calculateEdmondsKarpMaximumFlow(net, u + g->size, v);
      if (flow < minimum) minimum = flow;
    }
  freeBooleanMatrix(adjacent, g->size);
  destroy_graph(net);
  return round(minimum);
}

unsigned countSpanningTrees(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  const unsigned n = g->size;
  if (n == 1) return 1;
  const unsigned m = n - 1;
  double laplacian[m][m] = {};
  for (unsigned u = 0; u < n; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next) {
      const unsigned v = e->destination;
      if (v < m) {
        laplacian[v][v] += 1;
        if (u < m) laplacian[u][v] -= 1;
      }
    }
  double determinant = 1;
  for (unsigned i = 0; i < m; i++) {
    unsigned pivot = i;
    for (unsigned j = i + 1; j < m; j++)
      if (fabs(laplacian[j][i]) > fabs(laplacian[pivot][i]))
        pivot = j;
    if (fabs(laplacian[pivot][i]) < 1e-9) return 0;
    if (pivot != i) {
      for (unsigned j = i; j < m; j++) {
        const double temporary = laplacian[i][j];
        laplacian[i][j] = laplacian[pivot][j];
        laplacian[pivot][j] = temporary;
      }
      determinant *= -1;
    }
    determinant *= laplacian[i][i];
    for (unsigned j = i + 1; j < m; j++) {
      if (fabs(laplacian[j][i]) < 1e-9) continue;
      const double factor = laplacian[j][i] / laplacian[i][i];
      for (unsigned k = i + 1; k < m; k++) laplacian[j][k] -= factor * laplacian[i][k];
    }
  }
  return (unsigned)round(determinant);
}

unsigned calculate_chromatic_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  unsigned *coloring = find_optimal_vertex_coloring(g);
  if (!coloring) return 0;
  unsigned maximum = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (coloring[v] >= maximum)
      maximum = coloring[v];
  free(coloring);
  return maximum + 1;
}

unsigned calculate_clique_number(const Graph *g) {
  if (!g) return 0;
  bool *clique = find_maximum_clique(g);
  if (!clique) return 0;
  unsigned size = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (clique[v])
      size++;
  free(clique);
  return size;
}

static unsigned calculateTreewidthRecursive(const Graph *g, bool adjacent[g->size][g->size], bool eliminated[g->size], unsigned remaining) {
  if (remaining == 0) return 0;
  unsigned minimum = UINT_MAX;
  bool backup[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      backup[u][v] = adjacent[u][v];
  for (unsigned u = 0; u < g->size; u++) {
    if (eliminated[u]) continue;
    unsigned degree = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !eliminated[v] && adjacent[u][v])
        degree++;
    if (degree >= minimum) continue;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !eliminated[v] && adjacent[u][v])
        for (unsigned w = 0; w < g->size; w++)
          if (u != w && v != w && !eliminated[w] && adjacent[u][w]) {
            adjacent[v][w] = true;
            adjacent[w][v] = true;
          }
    eliminated[u] = true;
    unsigned maximum = calculateTreewidthRecursive(g, adjacent, eliminated, remaining - 1);
    eliminated[u] = false;
    if (degree > maximum) maximum = degree;
    if (maximum < minimum) minimum = maximum;
    for (unsigned v = 0; v < g->size; v++)
      for (unsigned w = 0; w < g->size; w++)
        adjacent[v][w] = backup[v][w];
  }
  return minimum;
}

unsigned calculateTreewidth(const Graph *g) {
  if (!g || !g->edges || g->size <= 1) return 0;
  bool adjacent[g->size][g->size] = {};
  bool eliminated[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination] = true;
        adjacent[e->destination][v] = true;
      }
  return calculateTreewidthRecursive(g, adjacent, eliminated, g->size);
}

static void calculateDirectedEdgeConnectivityRecursive(
  const Graph *g, Graph *copy, unsigned v, const Edge *e, unsigned current, unsigned *minimum)
{
  if (current >= *minimum) return;
  if (countStronglyConnectedComponents(copy) >= 2) {
    *minimum = current;
    return;
  }
  if (!e) {
    if (v + 1 < g->size) calculateDirectedEdgeConnectivityRecursive(g, copy, v + 1, g->edges[v + 1], current, minimum);
    return;
  }
  calculateDirectedEdgeConnectivityRecursive(g, copy, v, e->next, current, minimum);
  delete_first_directed_edge(copy, v, e->destination);
  calculateDirectedEdgeConnectivityRecursive(g, copy, v, e->next, current + 1, minimum);
  add_directed_edge(copy, v, e->destination);
}

unsigned calculateDirectedEdgeConnectivity(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  Graph *copy = copy_graph(g);
  if (!copy) return UINT_MAX;
  unsigned minimum = UINT_MAX;
  calculateDirectedEdgeConnectivityRecursive(g, copy, 0, g->edges[0], 0, &minimum);
  destroy_graph(copy);
  return minimum;
}

unsigned calculateDegeneracy(const Graph *g) {
  if (!g || g->size == 0) return 0;
  unsigned *core = calculateCoreDecomposition(g);
  if (!core) return 0;
  unsigned degeneracy = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (core[v] > degeneracy)
      degeneracy = core[v];
  free(core);
  return degeneracy;
}

unsigned calculate_vertex_connectivity(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  unsigned minimum = g->size - 1;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (u == v) continue;
      unsigned local = calculate_local_vertex_connectivity(g, u, v);
      if (local < minimum) minimum = local;
    }
  return minimum;
}

unsigned calculateEdgeConnectivity(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  unsigned minimum = UINT_MAX;
  for (unsigned v = 1; v < g->size; v++) {
    unsigned flow = calculateLocalEdgeConnectivity(g, 0, v);
    if (flow < minimum) minimum = flow;
    flow = calculateLocalEdgeConnectivity(g, v, 0);
    if (flow < minimum) minimum = flow;
    if (minimum == 0) return 0;
  }
  return minimum;
}

static unsigned count_automorphisms_recursive(const Graph *g, unsigned *permutation, unsigned v) {
  if (v >= g->size) return is_automorphism(g, permutation) ? 1 : 0;
  unsigned count = 0;
  for (unsigned u = v; u < g->size; u++) {
    unsigned temporary = permutation[v];
    permutation[v] = permutation[u];
    permutation[u] = temporary;
    count += count_automorphisms_recursive(g, permutation, v + 1);
    permutation[u] = permutation[v];
    permutation[v] = temporary;
  }
  return count;
}

unsigned count_automorphisms(const Graph *g) {
  if (!g) return 0;
  if (g->size == 0) return 1;
  if (!g->edges) return 0;
  unsigned permutation[g->size];
  for (unsigned v = 0; v < g->size; v++) permutation[v] = v;
  return count_automorphisms_recursive(g, permutation, 0);
}

static bool isBipartiteWithRemovals(const Graph *g, bool removed[g->size]) {
  int color[g->size] = {};
  unsigned queue[g->size];
  for (unsigned start = 0; start < g->size; start++) {
    if (removed[start] || color[start] != 0) continue;
    unsigned head = 0, tail = 0;
    queue[tail++] = start;
    color[start] = 1;
    while (head < tail) {
      unsigned u = queue[head++];
      for (Edge *e = g->edges[u]; e; e = e->next) {
        if (e->destination >= g->size || removed[e->destination]) continue;
        if (color[e->destination] == 0) {
          color[e->destination] = color[u] == 1 ? 2 : 1;
          queue[tail++] = e->destination;
        } else if (color[e->destination] == color[u]) {
          return false;
        }
      }
    }
  }
  return true;
}

static void findMinimumBipartiteRemovals(const Graph *g, unsigned v, unsigned count, unsigned *frustration, bool removed[g->size]) {
  if (count >= *frustration) return;
  if (v == g->size) {
    if (isBipartiteWithRemovals(g, removed)) *frustration = count;
    return;
  }
  findMinimumBipartiteRemovals(g, v + 1, count, frustration, removed);
  removed[v] = true;
  findMinimumBipartiteRemovals(g, v + 1, count + 1, frustration, removed);
  removed[v] = false;
}

unsigned calculateVertexFrustrationNumber(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool removed[g->size] = {};
  unsigned frustration = g->size;
  findMinimumBipartiteRemovals(g, 0, 0, &frustration, removed);
  return frustration;
}

static void calculateEdgeFrustrationNumberRecursively(const Graph *g, unsigned v, bool colors[], unsigned current, unsigned *frustration) {
  if (current >= *frustration) return;
  if (v >= g->size) {
    *frustration = current;
    return;
  }
  colors[v] = false;
  unsigned conflicts_false = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < v && colors[e->destination] == false)
      conflicts_false++;
  calculateEdgeFrustrationNumberRecursively(g, v + 1, colors, current + conflicts_false, frustration);
  colors[v] = true;
  unsigned conflicts_true = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < v && colors[e->destination] == true)
      conflicts_true++;
  calculateEdgeFrustrationNumberRecursively(g, v + 1, colors, current + conflicts_true, frustration);
}

unsigned calculateEdgeFrustrationNumber(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool colors[g->size];
  unsigned frustration = UINT_MAX;
  calculateEdgeFrustrationNumberRecursively(g, 0, colors, 0, &frustration);
  return frustration;
}

unsigned calculate_independence_number(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool set[g->size] = {};
  unsigned maximum = 0;
  while (true) {
    bool independent = true;
    unsigned count = 0;
    for (unsigned v = 0; v < g->size && independent; v++)
      if (set[v]) {
        count++;
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size && set[e->destination])
            independent = false;
      }
    if (independent && count > maximum) maximum = count;
    unsigned v = 0;
    while (v < g->size && set[v]) set[v++] = false;
    if (v == g->size) break;
    set[v] = true;
  }
  return maximum;
}

unsigned calculateDominatingNumber(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned minimum = g->size;
  bool set[g->size] = {};
  while (true) {
    bool covered[g->size] = {};
    unsigned size = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (set[v]) {
        size++;
        covered[v] = true;
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size)
            covered[e->destination] = true;
      }
    bool dominating = true;
    for (unsigned v = 0; v < g->size; v++)
      if (!covered[v]) {
        dominating = false;
        break;
      }
    if (dominating && size < minimum) minimum = size;
    unsigned v = 0;
    while (v < g->size && set[v]) set[v++] = false;
    if (v == g->size) break;
    set[v] = true;
  }
  return minimum;
}

unsigned calculateVertexCoverNumber(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool chosen[g->size];
  for (unsigned k = 0; k <= g->size; k++) {
    for (unsigned v = 0; v < g->size; v++) chosen[v] = v < k;
    while (true) {
      bool cover = true;
      for (unsigned v = 0; v < g->size; v++) {
        for (const Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size && !chosen[v] && !chosen[e->destination]) {
            cover = false;
            break;
          }
        if (!cover) break;
      }
      if (cover) return k;
      bool swap = false;
      unsigned u = 0;
      for (unsigned v = 1; v < g->size; v++)
        if (chosen[v - 1]) {
          chosen[v - 1] = false;
          if (!chosen[v]) {
            chosen[v] = true;
            swap = true;
            break;
          } else {
            chosen[u++] = true;
          }
        }
      if (!swap) break;
    }
  }
  return g->size;
}

static unsigned calculate_pathwidth_recursive(const Graph *g, unsigned *ordering, unsigned i) {
  if (i >= g->size) return calculate_layout_pathwidth(g, ordering);
  unsigned best = UINT_MAX;
  for (unsigned j = i; j < g->size; j++) {
    unsigned temporary = ordering[i];
    ordering[i] = ordering[j];
    ordering[j] = temporary;
    unsigned result = calculate_pathwidth_recursive(g, ordering, i + 1);
    if (result < best) best = result;
    ordering[j] = ordering[i];
    ordering[i] = temporary;
  }
  return best;
}

unsigned calculate_pathwidth(const Graph *g) {
  if (!g || g->size <= 1 || !g->edges) return 0;
  unsigned ordering[g->size];
  for (unsigned v = 0; v < g->size; v++) ordering[v] = v;
  return calculate_pathwidth_recursive(g, ordering, 0);
}

unsigned calculateCliqueWidth(const Graph *g) {
  if (!g || !g->edges) return 0;
  if (g->size <= 2) return g->size;
  bool target[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        target[v][e->destination] = true;
  unsigned max_ops = 3 * g->size;
  for (unsigned k = 2; k < g->size; k++) {
    unsigned op[max_ops] = {};
    unsigned p1[max_ops] = {};
    unsigned p2[max_ops] = {};
    bool more = true;
    while (more) {
      bool current[g->size][g->size] = {};
      unsigned label[g->size] = {};
      bool stack_members[g->size][g->size] = {};
      unsigned stack_top = 0;
      unsigned vertices_used = 0;
      bool valid = true;
      for (unsigned s = 0; s < max_ops && valid; s++) {
        if (op[s] == 0) {
          if (vertices_used >= g->size || stack_top >= g->size) { valid = false; break; }
          unsigned v = vertices_used++;
          stack_members[stack_top][v] = true;
          label[v] = p1[s] % k;
          stack_top++;
        }
        else if (op[s] == 1) {
          if (stack_top == 0 || p1[s] % k == p2[s] % k) { valid = false; break; }
          unsigned i = p1[s] % k, j = p2[s] % k;
          for (unsigned u = 0; u < g->size; u++)
            if (stack_members[stack_top - 1][u] && label[u] == i)
              for (unsigned v = 0; v < g->size; v++)
                if (stack_members[stack_top - 1][v] && label[v] == j)
                  current[u][v] = current[v][u] = true;
        }
        else if (op[s] == 2) {
          if (stack_top == 0 || p1[s] % k == p2[s] % k) { valid = false; break; }
          unsigned i = p1[s] % k, j = p2[s] % k;
          for (unsigned u = 0; u < g->size; u++)
            if (stack_members[stack_top - 1][u] && label[u] == i)
              label[u] = j;
        }
        else if (op[s] == 3) {
          if (stack_top < 2) { valid = false; break; }
          for (unsigned u = 0; u < g->size; u++) {
            if (stack_members[stack_top - 1][u]) {
              stack_members[stack_top - 2][u] = true;
              stack_members[stack_top - 1][u] = false;
            }
          }
          stack_top--;
        }
      }
      if (valid && vertices_used == g->size && stack_top == 1) {
        bool match = true;
        for (unsigned u = 0; u < g->size && match; u++)
          for (unsigned v = 0; v < g->size && match; v++)
            if (current[u][v] != target[u][v])
              match = false;
        if (match) return k;
      }
      unsigned s = 0;
      while (s < max_ops) {
        if (++p2[s] < k) break;
        p2[s] = 0;
        if (++p1[s] < (g->size > k ? g->size : k)) break;
        p1[s] = 0;
        if (++op[s] < 4) break;
        op[s] = 0;
        s++;
      }
      if (s == max_ops) more = false;
    }
  }
  return g->size;
}

static unsigned calculate_carving_width_recursive(
  const Graph *g, unsigned v, const bool *s1, bool *s2, bool *s3, unsigned c1, unsigned c2, unsigned c3)
{
  if (c1 < 2) return 0;
  if (v >= g->size) {
    if (c2 == 0 || c3 == 0) return -1U;
    bool s4[g->size] = {}, s5[g->size] = {};
    unsigned w1 = calculate_carving_width_recursive(g, 0, s2, s4, s5, c2, 0, 0);
    unsigned w2 = calculate_carving_width_recursive(g, 0, s3, s4, s5, c3, 0, 0);
    unsigned w3 = calculate_cut_size(g, s2);
    unsigned w4 = calculate_cut_size(g, s3);
    unsigned max = w1 > w2 ? w1 : w2;
    if (w3 > max) max = w3;
    if (w4 > max) max = w4;
    return max;
  }
  if (!s1[v]) return calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2, c3);
  s2[v] = true;
  unsigned w1 = calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2 + 1, c3);
  s2[v] = false;
  s3[v] = true;
  unsigned w2 = calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2, c3 + 1);
  s3[v] = false;
  return w1 < w2 ? w1 : w2;
}

unsigned calculate_carving_width(const Graph *g) {
  if (!g || g->size < 2) return 0;
  bool s1[g->size], s2[g->size] = {}, s3[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) s1[v] = true;
  return calculate_carving_width_recursive(g, 0, s1, s2, s3, g->size, 0, 0);
}

static unsigned calculate_cutwidth_recursive(const Graph *g, bool *placed, unsigned count) {
  if (count >= g->size) return 0;
  unsigned minimum = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++)
    if (!placed[v]) {
      placed[v] = true;
      unsigned current = calculate_cut_size(g, placed);
      unsigned remaining = calculate_cutwidth_recursive(g, placed, count + 1);
      unsigned peak = current > remaining ? current : remaining;
      if (peak < minimum) minimum = peak;
      placed[v] = false;
    }
  return minimum;
}

unsigned calculate_cutwidth(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return 0;
  bool placed[g->size] = {};
  return calculate_cutwidth_recursive(g, placed, 0);
}

static unsigned calculate_feedback_vertex_set_number_recursive(const Graph *g, unsigned v, bool *kept, unsigned retained) {
  if (v >= g->size) return is_subgraph_cyclic(g, kept) ? g->size : g->size - retained;
  kept[v] = true;
  unsigned inclusion = calculate_feedback_vertex_set_number_recursive(g, v + 1, kept, retained + 1);
  kept[v] = false;
  unsigned exclusion = calculate_feedback_vertex_set_number_recursive(g, v + 1, kept, retained);
  return inclusion < exclusion ? inclusion : exclusion;
}

unsigned calculate_feedback_vertex_set_number(const Graph *g) {
  if (!g) return 0;
  bool kept[g->size] = {};
  return calculate_feedback_vertex_set_number_recursive(g, 0, kept, 0);
}

static unsigned calculate_feedback_arc_set_number_recursive(const Graph *g, bool *placed, unsigned depth, unsigned cost) {
  if (depth >= g->size) return cost;
  unsigned best = -1;
  for (unsigned v = 0; v < g->size; v++)
    if (!placed[v]) {
      placed[v] = true;
      unsigned penalty = 0;
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && placed[e->destination])
          penalty++;
      unsigned result = calculate_feedback_arc_set_number_recursive(g, placed, depth + 1, cost + penalty);
      if (result < best) best = result;
      placed[v] = false;
    }
  return best;
}

unsigned calculate_feedback_arc_set_number(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool placed[g->size] = {};
  return calculate_feedback_arc_set_number_recursive(g, placed, 0, 0);
}

unsigned find_source(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return -1;
  bool target[graph->size] = {};
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
      if (edge->destination < graph->size)
        target[edge->destination] = true;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (!target[vertex])
      return vertex;
  return -1;
}

unsigned find_sink(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return -1;
  for (unsigned vertex = 0; vertex < graph->size; vertex++)
    if (!graph->edges[vertex])
      return vertex;
  return -1;
}

/*
 * Graph integrity is a vital structural vulnerability metric in graph theory designed to evaluate how robust a network
 * is against targeted disruptions and how operational it remains once those disruptions occur. Traditional network
 * metrics, such as standard vertex or edge connectivity, focus exclusively on the minimum number of elements that must
 * be removed to disconnect a graph, completely ignoring the structural state of what remains behind. Graph integrity
 * fixes this limitation by creating a dual optimization problem that balances the cost of an attack against the
 * resulting damage. It is defined as the minimum possible value, across all choices of vertex subsets to remove, of
 * the number of removed vertices plus the number of vertices in the largest surviving connected component. This
 * mathematical formulation makes it uniquely suited for testing real-world network resilience, such as assessing how a
 * power grid, a communication system, or a supply chain behaves under targeted failure, ensuring that an optimal
 * attack cannot isolate a massive, functional cluster while expending minimal effort. Because finding this exact
 * balance requires evaluating the fragmentation of the network across a massive combination of possibilities,
 * calculating graph integrity is a known NP-complete problem for general graphs, meaning that exact calculations scale
 * exponentially with network size and ultimately require exhaustive exploration strategies.
 */

static unsigned calculate_graph_integrity_recursive(const Graph *g, bool *set, unsigned u, unsigned count) {
  if (u >= g->size) return count + calculate_subgraph_maximum_component_size(g, set);
  set[u] = false;
  unsigned without = calculate_graph_integrity_recursive(g, set, u + 1, count + 1);
  set[u] = true;
  unsigned with = calculate_graph_integrity_recursive(g, set, u + 1, count);
  return without < with ? without : with;
}

unsigned calculate_graph_integrity(const Graph *g) {
  if (!g || g->size == 0) return 0;
  bool set[g->size];
  return calculate_graph_integrity_recursive(g, set, 0, 0);
}
static void calculate_cycle_rank_dfs1(const Graph *g, unsigned v, bool visited[g->size], unsigned order[g->size], unsigned *count) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (!visited[e->destination])
      calculate_cycle_rank_dfs1(g, e->destination, visited, order, count);
  order[(*count)++] = v;
}

static void calculate_cycle_rank_dfs2(const Graph *g, unsigned u, bool visited[g->size]) {
  visited[u] = true;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (u == e->destination && !visited[v])
        calculate_cycle_rank_dfs2(g, v, visited);
}

unsigned calculate_cycle_rank(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        total_edges++;
  bool visited[g->size] = {};
  unsigned order[g->size];
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v])
      calculate_cycle_rank_dfs1(g, v, visited, order, &count);
  for (unsigned v = 0; v < g->size; v++) visited[v] = false;
  unsigned scc_count = 0;
  for (unsigned i = g->size; i > 0; i--) {
    unsigned v = order[i - 1];
    if (!visited[v]) {
      scc_count++;
      calculate_cycle_rank_dfs2(g, v, visited);
    }
  }
  return total_edges + scc_count - g->size;
}

unsigned countSelfLoopsAtVertex(const Graph *g, unsigned v) {
  return count_matching_edges(g, v, v);
}

unsigned get_out_degree(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned n = 0;
  for (Edge *e = g->edges[v]; e; e = e->next) n++;
  return n;
}

unsigned getInDegree(const Graph *g, unsigned v) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned u = 0; u < g->size; u++) n += count_matching_edges(g, u, v);
  return n;
}

unsigned getDegree(const Graph *g, unsigned v) {
  return getInDegree(g, v) + get_out_degree(g, v) - countSelfLoopsAtVertex(g, v);
}

unsigned calculateUnweightedEccentricity(const Graph *g, unsigned v) {
  if (!g || v >= g->size) return 0;
  unsigned *distance = calculateUnweightedDistances(g, v);
  if (!distance) return 0;
  unsigned eccentricity = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (distance[u] > eccentricity)
      eccentricity = distance[u];
  free(distance);
  return eccentricity;
}

static unsigned countSimpleCyclesThroughVertexDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size], unsigned length) {
  if (v >= g->size || visited[v]) return 0;
  if (u == v && length >= 3) return 1;
  visited[v] = true;
  unsigned count = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughVertexDfs(g, u, e->destination, visited, length + 1);
  visited[v] = false;
  return count;
}

unsigned countSimpleCyclesThroughVertex(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  bool visited[g->size] = {};
  unsigned count = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughVertexDfs(g, v, e->destination, visited, 1);
  return count;
}

unsigned count_in_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, v, u))
      n++;
  return n;
}

unsigned count_out_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, u, v))
      n++;
  return n;
}

unsigned count_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u)))
      n++;
  return n;
}

unsigned calculate_vertex_h_index(const Graph *g, unsigned u) {
  if (!g || u >= g->size) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, u, v))
      count++;
  if (count == 0) return 0;
  unsigned i = 0;
  unsigned neighbors[count];
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, u, v)) {
      neighbors[i] = 0;
      for (unsigned w = 0; w < g->size; w++)
        if (u != w && v != w && has_directed_edge(g, v, w))
          neighbors[i]++;
      i++;
    }
  for (unsigned i = 0; i < count; i++)
    for (unsigned j = i + 1; j < count; j++)
      if (neighbors[i] < neighbors[j]) {
        unsigned temporary = neighbors[i];
        neighbors[i] = neighbors[j];
        neighbors[j] = temporary;
      }
  unsigned h = 0;
  while (h < count && neighbors[h] >= h + 1) h++;
  return h;
}

unsigned get_neighbor(const Graph *g, unsigned v, unsigned i) {
  if (!g || !g->edges || v >= g->size) return UINT_MAX;
  unsigned j = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (has_directed_edge(g, v, u)) {
      if (j == i) return u;
      j++;
    }
  return UINT_MAX;
}

unsigned getNeighborhoodSize(const Graph *g, unsigned v, unsigned k) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned *distance = malloc(g->size * sizeof(unsigned));
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  if (!distance || !queue) {
    free(distance); free(queue);
    return 0;
  }
  for (unsigned i = 0; i < g->size; i++) distance[i] = UINT_MAX;
  distance[v] = 0;
  unsigned front = 0, rear = 0;
  queue[rear++] = v;
  unsigned n = 1;
  while (front < rear) {
    v = queue[front++];
    if (distance[v] >= k) break;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && distance[e->destination] == UINT_MAX) {
        distance[e->destination] = distance[v] + 1;
        queue[rear++] = e->destination;
        n++;
      }
  }
  free(distance); free(queue);
  return n;
}

unsigned countCommonNeighbors(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  bool *neighbors = calloc(g->size, sizeof(bool));
  if (!neighbors) return 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size)
      neighbors[e->destination] = true;
  unsigned n = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && neighbors[e->destination]) {
      n++;
      neighbors[e->destination] = false;
    }
  free(neighbors);
  return n;
}

unsigned countShortestPaths(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  double *distance = malloc(g->size * sizeof(*distance));
  unsigned *paths = calloc(g->size, sizeof(*paths));
  bool *visited = calloc(g->size, sizeof(*visited));
  if (!distance || !paths || !visited) {
    free(distance);
    free(paths);
    free(visited);
    return 0;
  }
  for (unsigned x = 0; x < g->size; x++) distance[x] = INFINITY;
  distance[u] = 0;
  paths[u] = 1;
  while (true) {
    unsigned x = UINT_MAX;
    double minimum = INFINITY;
    for (unsigned y = 0; y < g->size; y++)
      if (!visited[y] && distance[y] < minimum) {
        minimum = distance[y];
        x = y;
      }
    if (x == UINT_MAX || x == v) break;
    visited[x] = true;
    for (Edge *e = g->edges[x]; e; e = e->next)
      if (e->destination < g->size && !visited[e->destination]) {
        if (distance[x] + e->weight < distance[e->destination]) {
          distance[e->destination] = distance[x] + e->weight;
          paths[e->destination] = paths[x];
        } else if (distance[x] + e->weight == distance[e->destination]) {
          if (paths[e->destination] > UINT_MAX - paths[x])
            paths[e->destination] = UINT_MAX;
          else
            paths[e->destination] += paths[x];
        }
      }
  }
  unsigned n = paths[v];
  free(distance);
  free(paths);
  free(visited);
  return n;
}

unsigned calculate_unweighted_distance(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return UINT_MAX;
  unsigned distance[g->size], queue[g->size], head = 0, tail = 0;
  for (unsigned vertex = 0; vertex < g->size; vertex++) distance[vertex] = UINT_MAX;
  distance[u] = 0;
  queue[tail++] = u;
  while (head < tail) {
    unsigned current = queue[head++];
    for (Edge *e = g->edges[current]; e; e = e->next)
      if (e->destination < g->size && distance[e->destination] == UINT_MAX) {
        distance[e->destination] = distance[current] + 1;
        queue[tail++] = e->destination;
      }
  }
  return distance[v];
}

unsigned count_matching_edges(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  unsigned n = 0;
  for (const Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      n++;
  return n;
}

unsigned calculate_local_vertex_connectivity(const Graph *g, unsigned u, unsigned v) {
  if (!g || u >= g->size || v >= g->size || u == v) return 0;
  if (has_directed_edge(g, u, v)) return g->size - 1;
  bool *cut = getLocalVertexCut(g, u, v);
  if (!cut) return 0;
  unsigned connectivity = 0;
  for (unsigned w = 0; w < g->size; w++)
    if (cut[w])
      connectivity++;
  free(cut);
  return connectivity;
}

static bool calculateLocalEdgeConnectivityHelper(unsigned u, unsigned v, unsigned n, unsigned residual[n][n], bool visited[n]) {
  visited[u] = true;
  if (u == v) return true;
  for (unsigned w = 0; w < n; w++)
    if (!visited[w] && residual[u][w] > 0 && calculateLocalEdgeConnectivityHelper(w, v, n, residual, visited)) {
      residual[u][w]--;
      residual[w][u]++;
      return true;
    }
  return false;
}

unsigned calculateLocalEdgeConnectivity(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return 0;
  unsigned residual[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (const Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        residual[w][e->destination]++;
  unsigned flow = 0;
  while (true) {
    bool visited[g->size] = {};
    if (!calculateLocalEdgeConnectivityHelper(u, v, g->size, residual, visited)) break;
    flow++;
  }
  return flow;
}

static void canReachTargetHelper(const Graph *g, unsigned v, bool *reach) {
  reach[v] = true;
  for (unsigned u = 0; u < g->size; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination == v && !reach[u])
        canReachTargetHelper(g, u, reach);
}

static bool hasInfiniteWalkHelper(const Graph *g, unsigned v, const bool *reach, bool *visiting) {
  if (v >= g->size) return false;
  if (visiting[v]) return reach[v];
  visiting[v] = true;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (hasInfiniteWalkHelper(g, e->destination, reach, visiting))
      return true;
  visiting[v] = false;
  return false;
}

static unsigned countAcyclicWalksHelper(const Graph *g, unsigned u, unsigned v, const bool *reach) {
  if (u >= g->size || !reach[u]) return 0;
  if (u == v) return 1;
  unsigned total = 0;
  for (const Edge *e = g->edges[u]; e; e = e->next) {
    unsigned result = countAcyclicWalksHelper(g, e->destination, v, reach);
    if (total > UINT_MAX - result)
      return UINT_MAX;
    else
      total += result;
  }
  return total;
}

unsigned countWalks(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  bool reach[g->size] = {};
  bool visiting[g->size] = {};
  canReachTargetHelper(g, v, reach);
  if (hasInfiniteWalkHelper(g, u, reach, visiting)) return UINT_MAX;
  return countAcyclicWalksHelper(g, u, v, reach);
}

static unsigned countPathsDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size]) {
  if (u == v) return 1;
  if (visited[u]) return 0;
  visited[u] = true;
  unsigned count = 0;
  for (const Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size)
      count += countPathsDfs(g, e->destination, v, visited);
  visited[u] = false;
  return count;
}

unsigned countPaths(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  bool visited[g->size] = {};
  return countPathsDfs(g, u, v, visited);
}

static unsigned countDirectedTrailsDfs(const Graph *g, unsigned u, unsigned v, unsigned capacity[g->size][g->size]) {
  unsigned trails = u == v ? 1 : 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size && capacity[u][e->destination] > 0) {
      capacity[u][e->destination]--;
      trails += countDirectedTrailsDfs(g, e->destination, v, capacity);
      capacity[u][e->destination]++;
    }
  return trails;
}

unsigned countDirectedTrails(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  unsigned capacity[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        capacity[w][e->destination]++;
  return countDirectedTrailsDfs(g, u, v, capacity);
}

static unsigned countUndirectedTrailsDfs(const Graph *g, unsigned u, unsigned v, unsigned available[g->size][g->size]) {
  unsigned trails = u == v;
  for (const Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size && available[u][e->destination] > 0 && available[e->destination][u] > 0) {
      available[u][e->destination]--;
      if (u != e->destination) available[e->destination][u]--;
      trails += countUndirectedTrailsDfs(g, e->destination, v, available);
      available[u][e->destination]++;
      if (u != e->destination) available[e->destination][u]++;
    }
  return trails;
}

unsigned countUndirectedTrails(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  unsigned available[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (const Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        available[w][e->destination]++;
  return countUndirectedTrailsDfs(g, u, v, available);
}

static unsigned countSimpleCyclesThroughEdgeDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size]) {
  if (v >= g->size || visited[v]) return 0;
  if (u == v) return 1;
  visited[v] = true;
  unsigned count = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughEdgeDfs(g, u, e->destination, visited);
  visited[v] = false;
  return count;
}

unsigned countSimpleCyclesThroughEdge(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || !has_directed_edge(g, u, v)) return 0;
  bool visited[g->size] = {};
  visited[v] = true;
  unsigned count = 0;
  for (const Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != u)
      count += countSimpleCyclesThroughEdgeDfs(g, u, e->destination, visited);
  return count;
}

unsigned count_matching_weighted_edges(const Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size) return 0;
  unsigned n = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v && e->weight == weight)
      n++;
  return n;
}

unsigned get_unweighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned occurrence = 0;
  for (Edge *e2 = g->edges[v]; e2 != e; e2 = e2->next)
    if (e2->destination == e->destination)
      occurrence++;
  return occurrence;
}

unsigned get_weighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned occurrence = 0;
  for (Edge *e2 = g->edges[v]; e2 != e; e2 = e2->next)
    if (e2->destination == e->destination && e2->weight == e->weight)
      occurrence++;
  return occurrence;
}

unsigned get_subset_size(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return UINT_MAX;
  unsigned size = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v])
      size++;
  return size;
}

unsigned get_first_vertex_in_subset(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return UINT_MAX;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v])
      return v;
  return UINT_MAX;
}

unsigned calculate_cut_size(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && set[v] && !set[e->destination])
        n++;
  return n;
}

static void count_subgraph_components_recursive(const Graph *g, const bool *set, unsigned v, bool *visited) {
  visited[v] = true;
  for (Edge *edge = g->edges[v]; edge; edge = edge->next)
    if (edge->destination < g->size && set[edge->destination] && !visited[edge->destination])
      count_subgraph_components_recursive(g, set, edge->destination, visited);
}

unsigned count_subgraph_components(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return 0;
  bool visited[g->size] = {};
  unsigned components = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v] && !visited[v]) {
      count_subgraph_components_recursive(g, set, v, visited);
      components++;
    }
  return components;
}

static unsigned calculate_subgraph_maximum_component_size_recursive(const Graph *graph, const bool *set, unsigned v, bool *visited)
{
  visited[v] = true;
  unsigned count = 1;
  for (Edge *edge = graph->edges[v]; edge; edge = edge->next)
    if (edge->destination < graph->size && set[edge->destination] && !visited[edge->destination])
      count += calculate_subgraph_maximum_component_size_recursive(graph, set, edge->destination, visited);
  return count;
}

unsigned calculate_subgraph_maximum_component_size(const Graph *graph, const bool *set) {
  if (!graph || graph->size == 0 || !graph->edges || !set) return 0;
  bool visited[graph->size] = {};
  unsigned maximum = 0;
  for (unsigned v = 0; v < graph->size; v++)
    if (set[v] && !visited[v]) {
      unsigned count = calculate_subgraph_maximum_component_size_recursive(graph, set, v, visited);
      if (count > maximum) maximum = count;
    }
  return maximum;
}

unsigned calculateBandwidth(const Graph *g, const unsigned *ordering) {
  if (!g || !ordering) return 0;
  unsigned *position = malloc(g->size * sizeof(unsigned));
  if (!position) return 0;
  for (unsigned i = 0; i < g->size; i++)
    if (ordering[i] < g->size)
      position[ordering[i]] = i;
  unsigned bandwidth = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        unsigned i = position[v];
        unsigned j = position[e->destination];
        unsigned distance = i >= j ? i - j : j - i;
        if (distance > bandwidth) bandwidth = distance;
      }
  free(position);
  return bandwidth;
}

unsigned calculate_layout_pathwidth(const Graph *g, const unsigned *ordering) {
  unsigned maximum = 0;
  for (unsigned i = 0; i < g->size; i++) {
    unsigned separation = 0;
    for (unsigned j = 0; j <= i; j++)
      for (Edge *e = g->edges[ordering[j]]; e; e = e->next) {
        bool external = true;
        for (unsigned k = 0; k <= i; k++)
          if (ordering[k] == e->destination)
            external = false;
        if (external) {
          separation++;
          break;
        }
      }
    if (separation > maximum) maximum = separation;
  }
  return maximum;
}



[[nodiscard]] unsigned *getInDegrees(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *degrees = calloc(g->size, sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        degrees[e->destination]++;
  return degrees;
}

[[nodiscard]] unsigned *getOutDegrees(const Graph *g) {
  if (!g) return nullptr;
  unsigned *degrees = calloc(g->size, sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++) degrees[v] = get_out_degree(g, v);
  return degrees;
}

[[nodiscard]] unsigned *getDegrees(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *degrees = calloc(g->size, sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        degrees[v]++;
        degrees[e->destination]++;
      }
  return degrees;
}

[[nodiscard]] unsigned *getInDegreeDistribution(const Graph *g) {
  if (!g) return nullptr;
  unsigned *degree = getInDegrees(g);
  unsigned *distribution = calloc(g->size, sizeof(unsigned));
  if (!degree || !distribution) {
    free(degree);
    free(distribution);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (degree[v] < g->size)
      distribution[degree[v]]++;
  free(degree);
  return distribution;
}

[[nodiscard]] unsigned *getOutDegreeDistribution(const Graph *g) {
  if (!g) return nullptr;
  unsigned *distribution = calloc(g->size, sizeof(unsigned));
  if (!distribution) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) < g->size)
      distribution[get_out_degree(g, v)]++;
  return distribution;
}

[[nodiscard]] unsigned *findGreedyVertexColoring(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *colors = malloc(g->size * sizeof(unsigned));
  if (!colors) return nullptr;
  for (unsigned v = 0; v < g->size; v++) colors[v] = UINT_MAX;
  bool available[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned c = 0; c < g->size; c++) available[c] = true;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && colors[e->destination] != UINT_MAX)
        available[colors[e->destination]] = false;
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination == u && colors[v] != UINT_MAX)
          available[colors[v]] = false;
    unsigned c = 0;
    while (!available[c]) c++;
    colors[u] = c;
  }
  return colors;
}

static bool can_be_colored(const Graph *g, unsigned *coloring, unsigned v, unsigned maximum) {
  if (v >= g->size) return is_proper_coloring(g, coloring);
  for (unsigned c = 0; c < maximum; c++) {
    coloring[v] = c;
    if (can_be_colored(g, coloring, v + 1, maximum)) return true;
  }
  return false;
}

[[nodiscard]] unsigned *find_optimal_vertex_coloring(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *coloring = malloc(g->size * sizeof(unsigned));
  if (!coloring) return nullptr;
  for (unsigned maximum = 0; maximum <= g->size; maximum++)
    if (can_be_colored(g, coloring, 0, maximum))
      return coloring;
  free(coloring);
  return nullptr;
}

[[nodiscard]] unsigned *findWelchPowellGraphColoring(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == v)
        return nullptr;
  unsigned *neighbor_mask = calloc(g->size, sizeof(unsigned));
  unsigned *counts = calloc(g->size, sizeof(unsigned));
  unsigned *vertices = malloc(g->size * sizeof(unsigned));
  unsigned *degrees = calloc(g->size, sizeof(unsigned));
  unsigned *blocked_colors = calloc(g->size + 1, sizeof(unsigned));
  unsigned *colors = calloc(g->size, sizeof(unsigned));
  if (!neighbor_mask || !counts || !vertices || !degrees || !blocked_colors || !colors) {
    free(neighbor_mask);
    free(counts);
    free(vertices);
    free(degrees);
    free(blocked_colors);
    free(colors);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) {
    const unsigned marker = u + 1;
    for (const Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (v < g->size && neighbor_mask[v] != marker) {
        neighbor_mask[v] = marker;
        degrees[u]++;
      }
    }
    counts[degrees[u]]++;
  }
  free(neighbor_mask);
  unsigned total = 0;
  for (unsigned degree = g->size; degree > 0; degree--) {
    unsigned count = counts[degree - 1];
    counts[degree - 1] = total;
    total += count;
  }
  for (unsigned v = 0; v < g->size; v++) vertices[counts[degrees[v]]++] = v;
  free(counts);
  for (unsigned i = 0; i < g->size; i++) {
    unsigned u = vertices[i];
    for (const Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (v < g->size && colors[v] != 0) blocked_colors[colors[v]] = u + 1;
    }
    unsigned assigned_color = 1;
    while (blocked_colors[assigned_color] == u + 1) assigned_color++;
    colors[u] = assigned_color;
  }
  free(degrees);
  free(vertices);
  free(blocked_colors);
  return colors;
}

[[nodiscard]] unsigned *find_greedy_edge_coloring(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned edge_count = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < u)
        edge_count++;
  if (edge_count == 0) return nullptr;
  unsigned *colors = malloc(edge_count * sizeof(unsigned));
  for (unsigned u = 0; u < edge_count; u++) colors[u] = edge_count;
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e1 = g->edges[u]; e1; e1 = e1->next) {
      if (e1->destination >= u) continue;
      bool used_colors[edge_count] = {};
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next) {
          if (e2->destination >= v) continue;
          if (i != j && colors[j] != edge_count)
            if (u == v || u == e2->destination || e1->destination == v || e1->destination == e2->destination)
              used_colors[colors[j]] = true;
          j++;
        }
      unsigned color = 0;
      while (used_colors[color]) color++;
      colors[i] = color;
      i++;
    }
  return colors;
}

static bool find_optimal_edge_coloring_recursive(const Graph *g, unsigned *coloring, unsigned num_edges, unsigned i, unsigned max_colors) {
  if (i >= num_edges) return is_proper_edge_coloring(g, coloring);
  for (unsigned color = 0; color < max_colors; color++) {
    coloring[i] = color;
    if (find_optimal_edge_coloring_recursive(g, coloring, num_edges, i + 1, max_colors)) return true;
  }
  return false;
}

[[nodiscard]] unsigned *find_optimal_edge_coloring(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v < e->destination)
        total_edges++;
  if (total_edges == 0) return nullptr;
  unsigned *coloring = malloc(total_edges * sizeof(unsigned));
  if (!coloring) return nullptr;
  for (unsigned max_colors = 1; max_colors <= total_edges; max_colors++)
    if (find_optimal_edge_coloring_recursive(g, coloring, total_edges, 0, max_colors))
      return coloring;
  free(coloring);
  return nullptr;
}

[[nodiscard]] unsigned *getStronglyConnectedComponents(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  bool *visited = malloc(g->size * sizeof(bool));
  Graph *transpose = createTranspose(g);
  unsigned *components = malloc(g->size * sizeof(unsigned));
  if (!queue || !visited || !transpose || !components) {
    free(queue);
    free(visited);
    destroy_graph(transpose);
    free(components);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) components[v] = UINT_MAX;
  for (unsigned u = 0; u < g->size; u++) {
    if (components[u] < UINT_MAX) continue;
    for (unsigned v = 0; v < g->size; v++) visited[v] = false;
    unsigned head = 0, tail = 0;
    visited[u] = true;
    queue[tail++] = u;
    while (head < tail)
      for (Edge *e = g->edges[queue[head++]]; e; e = e->next)
        if (e->destination < g->size && !visited[e->destination]) {
          visited[e->destination] = true;
          queue[tail++] = e->destination;
        }
    components[u] = u;
    head = tail = 0;
    queue[tail++] = u;
    while (head < tail)
      for (Edge *e = transpose->edges[queue[head++]]; e; e = e->next)
        if (e->destination < transpose->size && components[e->destination] == UINT_MAX && visited[e->destination]) {
          components[e->destination] = u;
          queue[tail++] = e->destination;
        }
  }
  free(queue);
  free(visited);
  destroy_graph(transpose);
  return components;
}

static void getTopologicalSortDfs(const Graph *g, unsigned v, unsigned *ordering, unsigned *i, bool *visited) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (!visited[e->destination])
      getTopologicalSortDfs(g, e->destination, ordering, i, visited);
  ordering[--(*i)] = v;
}

[[nodiscard]] unsigned *getTopologicalSort(const Graph *g) {
  if (!is_valid(g) || hasDirectedCycle(g)) return nullptr;
  unsigned *ordering = malloc(g->size * sizeof(unsigned));
  bool *visited = calloc(g->size, sizeof(bool));
  if (!ordering || !visited) {
    free(ordering);
    free(visited);
    return nullptr;
  }
  unsigned i = g->size;
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v])
      getTopologicalSortDfs(g, v, ordering, &i, visited);
  free(visited);
  return ordering;
}

static bool searchForMaximumBipartiteMatching(const Graph *g, unsigned u, bool *visited, unsigned *match) {
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size && !visited[e->destination]) {
      visited[e->destination] = true;
      if (match[e->destination] == UINT_MAX || searchForMaximumBipartiteMatching(g, match[e->destination], visited, match)) {
        match[e->destination] = u;
        return true;
      }
    }
  return false;
}

[[nodiscard]] unsigned *findMaximumBipartiteMatching(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  bool *visited = malloc(g->size * sizeof(bool));
  unsigned *match = malloc(g->size * sizeof(unsigned));
  if (!visited || !match) {
    free(visited);
    free(match);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) match[v] = UINT_MAX;
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++) visited[v] = false;
    searchForMaximumBipartiteMatching(g, u, visited, match);
  }
  free(visited);
  return match;
}

static void searchMaximumUnweightedMatching(const Graph *g, unsigned u, Edge *e, unsigned *c, unsigned cc, unsigned *b, unsigned *bc) {
  if (!e) {
    if (u + 1 >= g->size) {
      if (cc > *bc) {
        *bc = cc;
        for (unsigned v = 0; v < g->size; v++) b[v] = c[v];
      }
      return;
    }
    searchMaximumUnweightedMatching(g, u + 1, g->edges[u + 1], c, cc, b, bc);
    return;
  }
  searchMaximumUnweightedMatching(g, u, e->next, c, cc, b, bc);
  unsigned v = e->destination;
  if (c[u] == UINT_MAX && c[v] == UINT_MAX && u != v) {
    c[u] = v;
    c[v] = u;
    searchMaximumUnweightedMatching(g, u, e->next, c, cc + 1, b, bc);
    c[u] = UINT_MAX;
    c[v] = UINT_MAX;
  }
}

[[nodiscard]] unsigned *findMaximumUnweightedMatching(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned *best = malloc(g->size * sizeof(unsigned));
  if (!best) return nullptr;
  unsigned current[g->size];
  for (unsigned i = 0; i < g->size; i++) best[i] = current[i] = UINT_MAX;
  unsigned bestCount = 0;
  searchMaximumUnweightedMatching(g, 0, g->edges[0], current, 0, best, &bestCount);
  return best;
}

static void searchMaximumWeightedMatching(const Graph *g, unsigned u, Edge *e, unsigned *c, double cw, unsigned *b, double *bw) {
  if (!e) {
    if (u + 1 >= g->size) {
      if (cw > *bw) {
        *bw = cw;
        for (unsigned i = 0; i < g->size; i++) b[i] = c[i];
      }
      return;
    }
    searchMaximumWeightedMatching(g, u + 1, g->edges[u + 1], c, cw, b, bw);
    return;
  }
  searchMaximumWeightedMatching(g, u, e->next, c, cw, b, bw);
  unsigned v = e->destination;
  if (c[u] == UINT_MAX && c[v] == UINT_MAX && u != v) {
    c[u] = v;
    c[v] = u;
    searchMaximumWeightedMatching(g, u, e->next, c, cw + e->weight, b, bw);
    c[u] = UINT_MAX;
    c[v] = UINT_MAX;
  }
}

[[nodiscard]] unsigned *findMaximumWeightedMatching(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned *best = malloc(g->size * sizeof(unsigned));
  if (!best) return nullptr;
  unsigned current[g->size];
  for (unsigned i = 0; i < g->size; i++) best[i] = current[i] = UINT_MAX;
  double bestWeight = -INFINITY;
  searchMaximumWeightedMatching(g, 0, g->edges[0], current, 0, best, &bestWeight);
  return best;
}

static void searchForMinimumEdgeCover(
  const Graph *g, unsigned v, const Edge *e, unsigned *current, unsigned currentCount, unsigned *minimum, unsigned *minimumCount)
{
  if (currentCount >= *minimumCount) return;
  if (!e) {
    if (v + 1 < g->size) {
      searchForMinimumEdgeCover(g, v + 1, g->edges[v + 1], current, currentCount, minimum, minimumCount);
      return;
    }
    bool covered = true;
    for (unsigned v = 0; v < g->size; v++)
      if (current[v] == UINT_MAX)
        covered = false;
    if (covered && currentCount < *minimumCount) {
      for (unsigned v = 0; v < g->size; v++) minimum[v] = current[v];
      *minimumCount = currentCount;
    }
    return;
  }
  searchForMinimumEdgeCover(g, v, e->next, current, currentCount, minimum, minimumCount);
  if (e->destination < g->size) {
    unsigned source = current[v];
    unsigned target = current[e->destination];
    current[v] = e->destination;
    current[e->destination] = v;
    searchForMinimumEdgeCover(g, v, e->next, current, currentCount + 1, minimum, minimumCount);
    current[v] = source;
    current[e->destination] = target;
  }
}

[[nodiscard]] unsigned *findMinimumEdgeCover(const Graph *g) {
  if (!g || !g->edges || g->size == 0) return nullptr;
  unsigned *current = malloc(g->size * sizeof(unsigned));
  unsigned *minimum = malloc(g->size * sizeof(unsigned));
  if (!minimum || !current) {
    free(current);
    free(minimum);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++) current[v] = minimum[v] = UINT_MAX;
  unsigned minimumCount = UINT_MAX;
  searchForMinimumEdgeCover(g, 0, g->edges[0], current, 0, minimum, &minimumCount);
  free(current);
  return minimum;
}

[[nodiscard]] unsigned *findApproximatedMinimumEdgeCover(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *cover = malloc(g->size * sizeof(unsigned));
  if (!cover) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    cover[v] = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (cover[v] == UINT_MAX && e->destination < g->size && cover[e->destination] == UINT_MAX && v != e->destination) {
        cover[v] = e->destination;
        cover[e->destination] = v;
      }
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (cover[v] == UINT_MAX || (e->destination < g->size && cover[e->destination] == UINT_MAX)) {
        cover[v] = e->destination;
        cover[e->destination] = v;
      }
  return cover;
}

[[nodiscard]] unsigned *calculateCoreDecomposition(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned n = g->size;
  unsigned *degrees = malloc(n * sizeof(unsigned));
  unsigned *vertices = malloc(n * sizeof(unsigned));
  unsigned *positions = malloc(n * sizeof(unsigned));
  unsigned *cores = malloc(n * sizeof(unsigned));
  if (!degrees || !vertices || !positions || !cores) {
    free(degrees);
    free(vertices);
    free(positions);
    free(cores);
    return nullptr;
  }
  unsigned maximum_degree = 0;
  for (unsigned v = 0; v < n; v++) {
    unsigned degree = 0;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < n)
        degree++;
    degrees[v] = degree;
    if (degree > maximum_degree) maximum_degree = degree;
  }
  unsigned *bin = calloc(maximum_degree + 1, sizeof(unsigned));
  if (!bin) {
    free(degrees);
    free(vertices);
    free(positions);
    free(cores);
    return nullptr;
  }
  for (unsigned v = 0; v < n; v++) bin[degrees[v]]++;
  unsigned start = 0;
  for (unsigned degree = 0; degree <= maximum_degree; degree++) {
    unsigned count = bin[degree];
    bin[degree] = start;
    start += count;
  }
  for (unsigned v = 0; v < n; v++) {
    unsigned degree = degrees[v];
    unsigned i = bin[degree];
    positions[v] = i;
    vertices[i] = v;
    bin[degree]++;
  }
  for (unsigned degree = maximum_degree; degree > 0; degree--) bin[degree] = bin[degree - 1];
  bin[0] = 0;
  for (unsigned i = 0; i < n; i++) {
    unsigned u = vertices[i];
    cores[u] = degrees[u];
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (v < n && degrees[v] > degrees[u]) {
        unsigned degree_v = degrees[v];
        unsigned position_v = positions[v];
        unsigned bin_start_v = bin[degree_v];
        unsigned w = vertices[bin_start_v];
        if (v != w) {
          positions[v] = bin_start_v;
          vertices[position_v] = w;
          positions[w] = position_v;
          vertices[bin_start_v] = v;
        }
        bin[degree_v]++;
        degrees[v]--;
      }
    }
  }
  free(degrees);
  free(vertices);
  free(positions);
  free(bin);
  return cores;
}

[[nodiscard]] unsigned *findCommunities(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  unsigned *partition = malloc(g->size * sizeof(unsigned));
  if (!partition) return nullptr;
  for (unsigned v = 0; v < g->size; v++) partition[v] = v;
  double current_modularity = calculateModularity(g, partition);
  bool active = true;
  while (active) {
    active = false;
    for (unsigned u = 0; u < g->size; u++) {
      unsigned original_community = partition[u];
      unsigned best_community = original_community;
      double maximum_modularity = current_modularity;
      for (const Edge *e = g->edges[u]; e; e = e->next) {
        if (e->destination >= g->size || partition[e->destination] == best_community) continue;
        partition[u] = partition[e->destination];
        double next_modularity = calculateModularity(g, partition);
        if (next_modularity > maximum_modularity) {
          maximum_modularity = next_modularity;
          best_community = partition[u];
        }
      }
      partition[u] = best_community;
      if (best_community != original_community) {
        current_modularity = maximum_modularity;
        active = true;
      }
    }
  }
  return partition;
}

[[nodiscard]] unsigned *findKTrusses(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *truss = calloc(g->size, sizeof(unsigned));
  if (!truss) return nullptr;
  bool adjacent[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size) {
        adjacent[u][e->destination] = true;
        adjacent[e->destination][u] = true;
      }
  for (unsigned k = 2; k <= g->size; k++) {
    bool changed = true;
    while (changed) {
      changed = false;
      for (unsigned u = 0; u < g->size; u++)
        for (unsigned v = 0; v < g->size; v++)
          if (adjacent[u][v]) {
            unsigned triangles = 0;
            for (unsigned w = 0; w < g->size; w++)
              if (adjacent[u][w] && adjacent[v][w])
                triangles++;
            if (triangles < k - 2) {
              adjacent[u][v] = false;
              adjacent[v][u] = false;
              changed = true;
            }
          }
    }
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (adjacent[u][v])
          truss[u] = k;
  }
  return truss;
}

[[nodiscard]] unsigned *findDegeneracyOrdering(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  if (g->size == 0) return malloc(sizeof(unsigned));
  unsigned *ordering = malloc(g->size * sizeof(unsigned));
  if (!ordering) return nullptr;
  bool removed[g->size] = {};
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minimum = -1;
    unsigned chosen = 0;
    for (unsigned u = 0; u < g->size; u++)
      if (!removed[u]) {
        unsigned degree = 0;
        for (unsigned v = 0; v < g->size; v++)
          if (!removed[v])
            for (Edge *e = g->edges[v]; e; e = e->next)
              if (v != e->destination && e->destination < g->size && !removed[e->destination] && (u == v || u == e->destination))
                degree++;
        if (degree < minimum) {
          minimum = degree;
          chosen = u;
        }
      }
    ordering[step] = chosen;
    removed[chosen] = true;
  }
  return ordering;
}

static void find_max_clique(
  const Graph *g, bool remaining[], bool current[], bool best[], unsigned *best_size, unsigned v, unsigned current_size)
{
  if (v >= g->size) {
    if (current_size > *best_size) {
      *best_size = current_size;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
    return;
  }
  find_max_clique(g, remaining, current, best, best_size, v + 1, current_size);
  if (remaining[v] && is_clique_extension(g, current, v)) {
    current[v] = true;
    find_max_clique(g, remaining, current, best, best_size, v + 1, current_size + 1);
    current[v] = false;
  }
}

[[nodiscard]] unsigned *calculate_clique_peeling(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  unsigned *result = malloc(g->size * sizeof(unsigned));
  if (!result) return nullptr;
  bool remaining[g->size];
  bool current[g->size] = {};
  bool best[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) remaining[v] = true;
  unsigned peeled_count = 0;
  unsigned clique_index = 0;
  while (peeled_count < g->size) {
    unsigned best_size = 0;
    for (unsigned v = 0; v < g->size; v++) best[v] = false;
    find_max_clique(g, remaining, current, best, &best_size, 0, 0);
    for (unsigned v = 0; v < g->size; v++)
      if (best[v]) {
        result[v] = clique_index;
        remaining[v] = false;
        peeled_count++;
      }
    clique_index++;
  }
  return result;
}

[[nodiscard]] unsigned *calculate_unweighted_eccentricity_distribution(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned *distribution = calloc(g->size + 1, sizeof(unsigned));
  if (!distribution) return nullptr;
  unsigned distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : g->size;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size)
        distance[u][e->destination] = 1;
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] < g->size && distance[w][v] < g->size)
          if (distance[u][w] + distance[w][v] < distance[u][v])
            distance[u][v] = distance[u][w] + distance[w][v];
  for (unsigned u = 0; u < g->size; u++) {
    unsigned eccentricity = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (distance[u][v] > eccentricity)
        eccentricity = distance[u][v];
    distribution[eccentricity]++;
  }
  return distribution;
}

[[nodiscard]] unsigned *find_k_cores_distribution(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  if (g->size == 0) return calloc(1, sizeof(unsigned));
  unsigned n = g->size;
  unsigned *dist = calloc(n, sizeof(unsigned));
  if (!dist) return nullptr;
  for (unsigned k = 0; k < n; k++) {
    bool active[n];
    for (unsigned u = 0; u < n; u++) active[u] = true;
    unsigned deg[n] = {};
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination != u)
          deg[u]++;
    bool changed = true;
    while (changed) {
      changed = false;
      for (unsigned u = 0; u < n; u++)
        if (active[u] && deg[u] < k) {
          active[u] = false;
          changed = true;
          for (Edge *e = g->edges[u]; e; e = e->next)
            if (e->destination < n && active[e->destination] && deg[e->destination] > 0)
              deg[e->destination]--;
        }
    }
    unsigned count = 0;
    for (unsigned u = 0; u < n; u++)
      if (active[u])
        count++;
    dist[k] = count;
    if (count == 0) break;
  }
  return dist;
}

[[nodiscard]] unsigned *calculateUnweightedDistances(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  unsigned *distances = malloc(g->size * sizeof(unsigned));
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  if (!distances || !queue) {
    free(distances);
    free(queue);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) distances[u] = UINT_MAX;
  distances[v] = 0;
  unsigned head = 0, tail = 0;
  queue[tail++] = v;
  while (head < tail) {
    unsigned u = queue[head++];
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (distances[e->destination] == UINT_MAX) {
        distances[e->destination] = distances[u] + 1;
        queue[tail++] = e->destination;
      }
  }
  free(queue);
  return distances;
}

static void getPreOrderSortDfs(const Graph *g, unsigned u, bool *visited, unsigned *order, unsigned *index) {
  visited[u] = true;
  order[(*index)++] = u;
  for (const Edge *e = g->edges[u]; e; e = e->next)
    if (!visited[e->destination])
      getPreOrderSortDfs(g, e->destination, visited, order, index);
}

[[nodiscard]] unsigned *getPreOrderSort(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  unsigned *order = malloc(g->size * sizeof(unsigned));
  bool *visited = calloc(g->size, sizeof(bool));
  if (!order || !visited) {
    free(order);
    free(visited);
    return nullptr;
  }
  unsigned index = 0;
  getPreOrderSortDfs(g, v, visited, order, &index);
  for (unsigned u = 0; u < g->size; u++)
    if (!visited[u])
      getPreOrderSortDfs(g, u, visited, order, &index);
  free(visited);
  return order;
}

static void getPostOrderSortDfs(const Graph *g, unsigned u, bool *visited, unsigned *order, unsigned *index) {
  visited[u] = true;
  for (const Edge *e = g->edges[u]; e; e = e->next)
    if (!visited[e->destination])
      getPostOrderSortDfs(g, e->destination, visited, order, index);
  order[(*index)++] = u;
}

[[nodiscard]] unsigned *getPostOrderSort(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  unsigned *order = malloc(g->size * sizeof(unsigned));
  bool *visited = calloc(g->size, sizeof(bool));
  if (!order || !visited) {
    free(order);
    free(visited);
    return nullptr;
  }
  unsigned index = 0;
  getPostOrderSortDfs(g, v, visited, order, &index);
  for (unsigned u = 0; u < g->size; u++)
    if (!visited[u])
      getPostOrderSortDfs(g, u, visited, order, &index);
  free(visited);
  return order;
}

[[nodiscard]] unsigned *getBreadthFirstSort(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  bool *visited = calloc(g->size, sizeof(bool));
  unsigned *result = malloc(g->size * sizeof(unsigned));
  if (!visited || !result) {
    free(visited);
    free(result);
    return nullptr;
  }
  unsigned head = 0;
  unsigned tail = 0;
  for (unsigned u = 0; u < g->size; u++) {
    const unsigned start = u == 0 ? v : u <= v ? u - 1 : u;
    if (visited[start]) continue;
    visited[start] = true;
    result[tail++] = start;
    while (head < tail)
      for (const Edge *e = g->edges[result[head++]]; e; e = e->next)
        if (!visited[e->destination]) {
          visited[e->destination] = true;
          result[tail++] = e->destination;
        }
  }
  free(visited);
  return result;
}

/*
 * A graphlet degree vector (GDV) is a highly effective, multi-dimensional topological signature used in network
 * analysis to capture the precise local structural role of a specific node within a graph. While the traditional
 * degree of a node simply counts its direct neighbors—essentially looking at a single link—the graphlet degree vector
 * generalizes this concept by counting the number of times a node participates in various small, connected,
 * non-isomorphic induced subgraphs called graphlets. Typically, researchers look at graphlets containing two, three,
 * four, or five nodes. Because these subgraphs have symmetrical properties, nodes within them occupy distinct
 * structural positions known as orbits. For instance, in a three-node path graphlet, the two outer nodes share one
 * orbit type because they are structurally identical, while the middle node occupies a different orbit type. A
 * graphlet degree vector breaks down a node's local connectivity across all possible orbits up to a certain graphlet
 * size—resulting in a 73-dimensional vector when looking at graphlets up to 5 nodes. By providing a detailed count of
 * how many times a node acts as the "root" for each distinct orbit, the GDV functions like a structural fingerprint.
 * This allows scientists to compare nodes across different parts of a network, or even between entirely different
 * networks, making it a cornerstone tool for detecting complex topological patterns, clustering similar nodes, and
 * matching proteins in biological interaction networks.
 */

[[nodiscard]] unsigned *calculate_graphlet_degree_vector(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  unsigned *gdv = calloc(4, sizeof(unsigned));
  if (!gdv) return nullptr;
  bool adjacent[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[u][e->destination] = true;
        adjacent[e->destination][u] = true;
      }
  for (unsigned u = 0; u < g->size; u++)
    if (u != v && adjacent[u][v])
      gdv[0]++;
  for (unsigned u = 0; u < g->size; u++)
    if (u != v)
      for (unsigned w = u + 1; w < g->size; w++)
        if (w != v) {
          int edge_count = adjacent[u][v] + adjacent[v][w] + adjacent[u][w];
          if (edge_count == 2) {
            if (adjacent[u][v] && adjacent[v][w]) {
              gdv[2]++;
            } else {
              gdv[1]++;
            }
          } else if (edge_count == 3) {
            gdv[3]++;
          }
        }
  return gdv;
}

[[nodiscard]] unsigned *findChinesePostmanTour(const Graph *g, unsigned *length) {
  if (!length) return nullptr;
  *length = 0;
  if (!g || g->size == 0 || !g->edges) return nullptr;

  double distance[g->size][g->size];
  unsigned next_node[g->size][g->size];
  unsigned adjacent[g->size][g->size] = {};
  unsigned degree[g->size] = {};
  unsigned odds[g->size] = {};

  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      distance[u][v] = u == v ? 0 : INFINITY;
      next_node[u][v] = v;
    }

  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination]++;
        degree[v]++;
        if (e->weight < distance[v][e->destination]) distance[v][e->destination] = e->weight;
      }

  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] + distance[w][v] < distance[u][v]) {
          distance[u][v] = distance[u][w] + distance[w][v];
          next_node[u][v] = next_node[u][w];
        }

  unsigned odd_count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (degree[v] % 2 != 0)
      odds[odd_count++] = v;

  bool paired[odd_count] = {};
  for (unsigned i = 0; i < odd_count; i++) {
    if (paired[i]) continue;
    unsigned best_j = UINT_MAX;
    double min_distance = INFINITY;

    for (unsigned j = i + 1; j < odd_count; j++)
      if (!paired[j] && distance[odds[i]][odds[j]] < min_distance) {
        min_distance = distance[odds[i]][odds[j]];
        best_j = j;
      }

    if (best_j != UINT_MAX) {
      paired[i] = paired[best_j] = true;
      unsigned current = odds[i], target = odds[best_j];
      while (current != target) {
        unsigned next = next_node[current][target];
        adjacent[current][next]++;
        adjacent[next][current]++;
        current = next;
      }
    }
  }

  unsigned max_edges = g->size * g->size * 2;
  unsigned current_path[max_edges];

  unsigned *tour = malloc(max_edges * sizeof(unsigned));
  if (!tour) return nullptr;

  unsigned path_top = 0, tour_top = 0;
  current_path[path_top++] = 0;

  while (path_top > 0) {
    unsigned u = current_path[path_top - 1];
    unsigned has_neighbor = 0;

    for (unsigned v = 0; v < g->size; v++)
      if (adjacent[u][v] > 0) {
        adjacent[u][v]--;
        adjacent[v][u]--;
        current_path[path_top++] = v;
        has_neighbor = 1;
        break;
      }

    if (!has_neighbor) tour[tour_top++] = current_path[--path_top];
  }

  *length = tour_top;
  return tour;
}

[[nodiscard]] unsigned *findEulerianPathOrCircuit(const Graph *g, unsigned *length) {
  if (!length) return nullptr;
  *length = 0;
  if (!g || g->size == 0 || !g->edges) return nullptr;
  int balance[g->size] = {};
  unsigned total_edges = 0, start_node = g->size;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        balance[v]++;
        balance[e->destination]--;
        total_edges++;
        if (start_node == g->size) start_node = v;
      }
  if (total_edges == 0) return nullptr;
  unsigned positive_balances = 0;
  unsigned negative_balances = 0;
  for (unsigned v = 0; v < g->size; v++) {
    if (balance[v] > 1 || balance[v] < -1) return nullptr;
    if (balance[v] == 1) {
      start_node = v;
      positive_balances++;
    } else if (balance[v] == -1) {
      negative_balances++;
    }
  }
  if (positive_balances > 1 || positive_balances != negative_balances) return nullptr;
  const Edge *current_edge[g->size];
  for (unsigned v = 0; v < g->size; v++) current_edge[v] = g->edges[v];
  unsigned stack[total_edges + 1], stack_size = 0, path_size = 0;
  unsigned *result = malloc((total_edges + 1) * sizeof(unsigned));
  if (!result) return nullptr;
  stack[stack_size++] = start_node;
  while (stack_size > 0) {
    unsigned v = stack[stack_size - 1];
    const Edge *e = current_edge[v];
    while (e && e->destination >= g->size) e = e->next;
    if (e) {
      current_edge[v] = e->next;
      stack[stack_size++] = e->destination;
    } else {
      result[total_edges - path_size++] = stack[--stack_size];
    }
  }
  if (path_size != total_edges + 1) {
    free(result);
    return nullptr;
  }
  *length = path_size;
  return result;
}

[[nodiscard]] unsigned *get_shortest_path(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return nullptr;
  double distance[g->size], parent[g->size];
  for (unsigned w = 0; w < g->size; w++) distance[w] = INFINITY;
  distance[u] = 0;
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned w = 0; w < g->size; w++)
      for (Edge *e = g->edges[w]; e; e = e->next)
        if (e->destination < g->size && distance[w] + e->weight < distance[e->destination]) {
          distance[e->destination] = distance[w] + e->weight;
          parent[e->destination] = w;
        }
  if (distance[v] == INFINITY) return nullptr;
  unsigned length = 1, current = v;
  while (current != u) {
    if (length > g->size) return nullptr;
    length++;
    current = parent[current];
  }
  unsigned *path = malloc(length * sizeof(unsigned));
  if (!path) return nullptr;
  current = v;
  for (unsigned i = length; i > 0; i--) {
    path[i - 1] = current;
    current = parent[current];
  }
  return path;
}

static bool find_isomorphic_mapping_recursive(const Graph *g1, const Graph *g2, unsigned *mapping, unsigned v) {
  if (v >= g1->size) return is_isomorphism(g1, g2, mapping);
  for (unsigned u = 0; u < g1->size; u++) {
    mapping[v] = u;
    if (find_isomorphic_mapping_recursive(g1, g2, mapping, v + 1)) return true;
  }
  return false;
}

[[nodiscard]] unsigned *find_isomorphic_mapping(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2 || g1->size != g2->size) return nullptr;
  unsigned *mapping = malloc(g1->size * sizeof(unsigned));
  if (!mapping) return nullptr;
  if (find_isomorphic_mapping_recursive(g1, g2, mapping, 0)) return mapping;
  free(mapping);
  return nullptr;
}



[[nodiscard]] unsigned **getAllPairsUnweightedDistances(const Graph *g) {
  if (!g) return nullptr;
  unsigned **distances = malloc(g->size * sizeof(unsigned *));
  if (!distances) return nullptr;
  for (unsigned v = 0; v < g->size; v++) distances[v] = calculateUnweightedDistances(g, v);
  for (unsigned u = 0; u < g->size; u++)
    if (!distances[u]) {
      for (unsigned v = 0; v < g->size; v++) free(distances[v]);
      free(distances);
      return nullptr;
    }
  return distances;
}

static void getBridgesDfs(
  const Graph *g, unsigned v, unsigned parent, unsigned *timer, unsigned *discovery, unsigned *low, unsigned **bridges, unsigned *count)
{
  discovery[v] = low[v] = ++(*timer);
  bool skipped = false;
  for (Edge *e = g->edges[v]; e; e = e->next) {
    if (e->destination == parent && !skipped) {
      skipped = true;
      continue;
    }
    if (discovery[e->destination] > 0) {
      if (discovery[e->destination] < low[v]) low[v] = discovery[e->destination];
    } else {
      getBridgesDfs(g, e->destination, v, timer, discovery, low, bridges, count);
      if (low[e->destination] < low[v]) low[v] = low[e->destination];
      if (low[e->destination] > discovery[v]) {
        unsigned *bridge = malloc(2 * sizeof(unsigned));
        if (bridge) {
          bridge[0] = v;
          bridge[1] = e->destination;
          bridges[*count] = bridge;
          (*count)++;
        }
      }
    }
  }
}

[[nodiscard]] unsigned **getBridges(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned *discovery = calloc(g->size, sizeof(unsigned));
  unsigned *low = calloc(g->size, sizeof(unsigned));
  unsigned **bridges = calloc(g->size + 1, sizeof(unsigned *));
  if ((g->size > 0 && (!discovery || !low)) || !bridges) {
    free(discovery);
    free(low);
    free(bridges);
    return nullptr;
  }
  unsigned timer = 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (discovery[v] == 0)
      getBridgesDfs(g, v, UINT_MAX, &timer, discovery, low, bridges, &count);
  free(discovery);
  free(low);
  return bridges;
}

static void collect_automorphisms(
  const Graph *g, unsigned *permutation, bool *chosen, unsigned u, unsigned ***automorphisms, unsigned *count)
{
  if (u >= g->size) {
    if (is_automorphism(g, permutation)) {
      unsigned **reallocated = realloc(*automorphisms, (*count + 1) * sizeof(unsigned *));
      if (!reallocated) return;
      *automorphisms = reallocated;
      (*automorphisms)[*count] = malloc(g->size * sizeof(unsigned));
      if (!(*automorphisms)[*count]) return;
      for (unsigned v = 0; v < g->size; v++) (*automorphisms)[*count][v] = permutation[v];
      (*count)++;
    }
    return;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (!chosen[v]) {
      chosen[v] = true;
      permutation[u] = v;
      collect_automorphisms(g, permutation, chosen, u + 1, automorphisms, count);
      chosen[v] = false;
    }
}

[[nodiscard]] unsigned **get_automorphism_group_generators(const Graph *g, unsigned *count) {
  if (count) *count = 0;
  if (!g || g->size == 0 || !count) return nullptr;
  unsigned permutation[g->size], total_automorphisms = 0, **automorphisms = nullptr;
  bool chosen[g->size] = {};
  collect_automorphisms(g, permutation, chosen, 0, &automorphisms, &total_automorphisms);
  if (total_automorphisms == 0) return nullptr;
  bool closure[total_automorphisms] = {}, is_generator[total_automorphisms] = {};
  closure[0] = true;
  for (unsigned i = 1; i < total_automorphisms; i++) {
    if (closure[i]) continue;
    is_generator[i] = closure[i] = true;
    bool progress = true;
    while (progress) {
      progress = false;
      for (unsigned x = 0; x < total_automorphisms; x++) {
        if (!closure[x]) continue;
        for (unsigned y = 0; y < total_automorphisms; y++) {
          if (!closure[y]) continue;
          for (unsigned z = 0; z < total_automorphisms; z++) {
            if (closure[z]) continue;
            bool match = true;
            for (unsigned v = 0; v < g->size; v++)
              if (automorphisms[z][v] != automorphisms[x][automorphisms[y][v]]) {
                match = false;
                break;
              }
            if (match) {
              closure[z] = true;
              progress = true;
            }
          }
        }
      }
    }
  }
  unsigned **generators = nullptr;
  for (unsigned i = 0; i < total_automorphisms; i++) {
    if (is_generator[i]) {
      unsigned **reallocated = realloc(generators, (*count + 1) * sizeof(unsigned *));
      if (!reallocated) continue;
      generators = reallocated;
      generators[*count] = automorphisms[i];
      (*count)++;
    } else {
      free(automorphisms[i]);
    }
  }
  free(automorphisms);
  return generators;
}



double getMinimumWeight(const Graph *g) {
  if (!g || !g->edges) return INFINITY;
  double minimum = INFINITY;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight < minimum)
        minimum = e->weight;
  return minimum;
}

double getMaximumWeight(const Graph *g) {
  if (!g || !g->edges) return -INFINITY;
  double maximum = -INFINITY;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight > maximum)
        maximum = e->weight;
  return maximum;
}

double sumWeights(const Graph *g) {
  if (!g || !g->edges) return 0;
  double sum = 0;
  double low = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next) {
      double term = e->weight + low;
      double high = sum + term;
      low = term - (high - sum);
      sum = high;
    }
  return sum;
}

double calculateWeightedRadius(const Graph *g) {
  if (!g) return INFINITY;
  double radius = INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    double eccentricity = calculateWeightedEccentricity(g, v);
    if (eccentricity < radius)
      radius = eccentricity;
  }
  return radius;
}

double calculateWeightedDiameter(const Graph *g) {
  if (!g) return -INFINITY;
  double diameter = -INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    double eccentricity = calculateWeightedEccentricity(g, v);
    if (eccentricity > diameter)
      diameter = eccentricity;
  }
  return diameter;
}

double calculate_density(const Graph *g) {
  if (!g || g->size < 2) return 0;
  return (double)count_directed_edges(g) / g->size / (g->size - 1);
}

double calculateAverageClusteringCoefficient(const Graph *g) {
  if (!g || g->size == 0) return 0;
  double sum = 0;
  double low = 0;
  for (unsigned v = 0; v < g->size; v++) {
    double term = calculateLocalClusteringCoefficient(g, v) + low;
    double high = sum + term;
    low = term - (high - sum);
    sum = high;
  }
  return sum / g->size;
}

double calculate_directed_weighted_girth(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return INFINITY;
  double m = INFINITY, d[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      d[u][v] = INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        d[u][e->destination] = e->weight;
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (d[u][w] + d[w][v] < d[u][v]) d[u][v] = d[u][w] + d[w][v];
  for (unsigned u = 0; u < g->size; u++)
    if (d[u][u] < m)
      m = d[u][u];
  return m < 0 ? -INFINITY : m;
}

double calculateUndirectedWeightedGirth(const Graph *g) {
  if (!g || !g->edges) return INFINITY;
  double *distances = malloc(g->size * sizeof(double));
  unsigned *parent = malloc(g->size * sizeof(unsigned));
  bool *visited = malloc(g->size * sizeof(bool));
  if (!distances || !parent || !visited) {
    free(distances); free(parent); free(visited);
    return INFINITY;
  }
  double minimum = INFINITY;
  for (unsigned start = 0; start < g->size; start++) {
    for (unsigned v = 0; v < g->size; v++) {
      distances[v] = INFINITY;
      parent[v] = UINT_MAX;
      visited[v] = false;
    }
    distances[start] = 0;
    while (true) {
      unsigned u = UINT_MAX;
      double distance = INFINITY;
      for (unsigned v = 0; v < g->size; v++)
        if (!visited[v] && distances[v] < distance) {
          distance = distances[v];
          u = v;
        }
      if (u == UINT_MAX) break;
      visited[u] = true;
      for (const Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && e->destination != parent[u]) {
          if (visited[e->destination]) {
            double cycle = distances[u] + distances[e->destination] + e->weight;
            if (cycle < minimum) minimum = cycle;
          } else if (distances[u] + e->weight < distances[e->destination]) {
            distances[e->destination] = distances[u] + e->weight;
            parent[e->destination] = u;
          }
        }
    }
  }
  free(distances); free(parent); free(visited);
  return minimum;
}

static double searchFordFulkersonMinCut(unsigned u, unsigned t, double flow, unsigned size, double cap[size][size], bool visited[size]) {
  if (u == t) return flow;
  visited[u] = true;
  for (unsigned v = 0; v < size; v++)
    if (!visited[v] && cap[u][v] > 1e-9) {
      double currentCap = flow < cap[u][v] ? flow : cap[u][v];
      double pushed = searchFordFulkersonMinCut(v, t, currentCap, size, cap, visited);
      if (pushed > 0) {
        cap[u][v] -= pushed;
        cap[v][u] += pushed;
        return pushed;
      }
    }
  return 0;
}

double calculateFordFulkersonMinCut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;

  double minCut = INFINITY;

  for (unsigned t = 1; t < g->size; t++) {
    double cap[g->size][g->size] = {};

    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        cap[u][e->destination] += e->weight;

    double totalFlow = 0, pushed;

    do {
      bool visited[g->size] = {};
      pushed = searchFordFulkersonMinCut(0, t, INFINITY, g->size, cap, visited);
      totalFlow += pushed;
    } while (pushed > 0);

    if (totalFlow < minCut) minCut = totalFlow;
  }

  return minCut;
}

double calculateStoerWagnerMinCut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;

  unsigned n = g->size;
  double w[n][n] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      w[u][e->destination] += e->weight;

  double minCut = INFINITY;

  while (n > 1) {
    double distance[n] = {};
    bool visited[n] = {};
    unsigned previous = 0, current = 0;

    for (unsigned step = 0; step < n; step++) {
      unsigned bestV = UINT_MAX;

      for (unsigned v = 0; v < n; v++)
        if (!visited[v] && (bestV == UINT_MAX || distance[v] > distance[bestV]))
          bestV = v;

      visited[bestV] = true;
      previous = current;
      current = bestV;

      for (unsigned v = 0; v < n; v++)
        if (!visited[v])
          distance[v] += w[current][v];
    }

    if (distance[current] < minCut) minCut = distance[current];

    for (unsigned v = 0; v < n; v++)
      if (v != previous && v != current) {
        w[previous][v] += w[current][v];
        w[v][previous] += w[v][current];
      }

    unsigned last = n - 1;

    if (current != last) {
      for (unsigned v = 0; v < n; v++) {
        w[current][v] = w[last][v];
        w[v][current] = w[v][last];
      }

      if (previous == last) previous = current;
    }

    n--;
  }

  return minCut;
}

static double searchBruteForceMinCut(const Graph *g, bool side[g->size], unsigned v) {
  if (v == g->size) {
    bool hasSideA = false;
    bool hasSideB = false;

    for (unsigned u = 0; u < g->size; u++)
      if (side[u])
        hasSideA = true;
      else
        hasSideB = true;

    if (!hasSideA || !hasSideB) return INFINITY;

    double cut = 0;

    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (side[u] && !side[e->destination])
          cut += e->weight;

    return cut;
  }

  side[v] = true;
  double cutA = searchBruteForceMinCut(g, side, v + 1);

  side[v] = false;
  double cutB = searchBruteForceMinCut(g, side, v + 1);

  return cutA < cutB ? cutA : cutB;
}

double calculateBruteForceMinCut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;
  bool side[g->size] = {};
  return searchBruteForceMinCut(g, side, 0);
}

double calculateMinCut(const Graph *g) {
  return calculateFordFulkersonMinCut(g);
}

double calculate_graph_energy(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double A[g->size][g->size] = {}, evals[g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        A[u][e->destination] = A[e->destination][u] = e->weight;
  jacobi_eigenvalues(g->size, A, evals);
  double energy = 0;
  for (unsigned i = 0; i < g->size; i++) energy += fabs(evals[i]);
  return energy;
}

double calculateAssortativityCoefficient(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double degree[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        degree[v]++;
  double a = 0, b = 0, c = 0, m = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        a += degree[v] * degree[e->destination];
        b += degree[v] + degree[e->destination];
        c += degree[v] * degree[v] + degree[e->destination] * degree[e->destination];
        m++;
      }
  double denominator = m * c / 2 - b * b / 4;
  return denominator != 0 ? (m * a - b * b / 4) / denominator : 0;
}

double calculate_algebraic_connectivity(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return 0;
  double L[g->size][g->size] = {}, evals[g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        L[u][u] += e->weight;
        L[u][e->destination] -= e->weight;
      }
  jacobi_eigenvalues(g->size, L, evals);
  return evals[1];
}

double calculate_global_efficiency(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return 0;
  double distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && e->weight > 0 && e->weight < distance[u][e->destination])
        distance[u][e->destination] = e->weight;
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] + distance[w][v] < distance[u][v])
          distance[u][v] = distance[u][w] + distance[w][v];
  double sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        sum += 1 / distance[u][v];
  return sum / g->size / (g->size - 1);
}

double calculateEffectiveGraphResistance(const Graph *g) {
  if (!g || g->size <= 1 || !g->edges) return 0;
  unsigned n = g->size;
  double matrix[n][2 * n];
  for (unsigned u = 0; u < n; u++) {
    for (unsigned v = 0; v < n; v++) {
      matrix[u][v] = 1.0 / n;
      matrix[u][v + n] = u == v ? 1 : 0;
    }
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n) {
        matrix[u][u] += e->weight;
        matrix[u][e->destination] -= e->weight;
      }
  }
  for (unsigned u = 0; u < n; u++) {
    double pivot = matrix[u][u];
    if (fabs(pivot) < 1e-9) return INFINITY;
    for (unsigned v = u; v < 2 * n; v++) matrix[u][v] /= pivot;
    for (unsigned w = 0; w < n; w++)
      if (w != u) {
        double factor = matrix[w][u];
        for (unsigned v = u; v < 2 * n; v++) matrix[w][v] -= factor * matrix[u][v];
      }
  }
  double trace = 0;
  for (unsigned u = 0; u < n; u++) trace += matrix[u][u + n];
  return n * (trace - 1);
}

double calculateRandicIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned degrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        degrees[v]++;
  double randic_index = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && v < e->destination && degrees[v] > 0 && degrees[e->destination] > 0)
        randic_index += 1 / sqrt((double)degrees[v] * degrees[e->destination]);
  return randic_index;
}

double calculateZagrebIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double sum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = 0;
    for (const Edge *e = g->edges[v]; e; e = e->next) degree++;
    sum += (double)degree * degree;
  }
  return sum;
}

double calculateSecondZagrebIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        unsigned degree_u = 0;
        for (const Edge *e_u = g->edges[u]; e_u; e_u = e_u->next) degree_u++;
        unsigned degree_v = 0;
        for (const Edge *e_v = g->edges[e->destination]; e_v; e_v = e_v->next) degree_v++;
        sum += (double)degree_u * degree_v;
      }
  return sum / 2;
}

double calculateNaturalConnectivity(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0.0;
  unsigned n = g->size;
  double (*matrix)[n] = calloc(n, sizeof(double[n]));
  if (!matrix) return 0.0;
  for (unsigned i = 0; i < n; i++)
    for (Edge *e = g->edges[i]; e; e = e->next)
      if (e->destination < n)
        matrix[i][e->destination] += e->weight;
  unsigned max_sweeps = 50;
  double epsilon = 1e-12;
  for (unsigned sweep = 0; sweep < max_sweeps; sweep++) {
    bool rotated = false;
    for (unsigned p = 0; p < n; p++)
      for (unsigned q = p + 1; q < n; q++) {
        double apq = matrix[p][q];
        if (fabs(apq) < epsilon) continue;
        rotated = true;
        double app = matrix[p][p];
        double aqq = matrix[q][q];
        double tau = (aqq - app) / (2.0 * apq);
        double t = tau >= 0.0 ? 1.0 / (tau + sqrt(1.0 + tau * tau)) : -1.0 / (-tau + sqrt(1.0 + tau * tau));
        double c = 1.0 / sqrt(1.0 + t * t);
        double s = t * c;
        double tau_opt = s / (1.0 + c);
        matrix[p][p] = app - t * apq;
        matrix[q][q] = aqq + t * apq;
        matrix[p][q] = 0.0;
        matrix[q][p] = 0.0;
        for (unsigned i = 0; i < n; i++)
          if (i != p && i != q) {
            double a_ip = matrix[i][p];
            double a_iq = matrix[i][q];
            matrix[i][p] = a_ip - s * (a_iq + tau_opt * a_ip);
            matrix[p][i] = matrix[i][p];
            matrix[i][q] = a_iq + s * (a_ip - tau_opt * a_iq);
            matrix[q][i] = matrix[i][q];
          }
      }
    if (!rotated) break;
  }
  double sum_exp = 0.0;
  for (unsigned i = 0; i < n; i++) sum_exp += exp(matrix[i][i]);
  free(matrix);
  return log(sum_exp / n);
}

double calculatePercolationThreshold(const Graph *g) {
  if (!g || g->size <= 1 || !g->edges) return 0.0;
  unsigned total_edges = 0;
  for (unsigned src = 0; src < g->size; src++)
    for (Edge *e = g->edges[src]; e; e = e->next)
      if (src < e->destination && e->destination < g->size)
        total_edges++;
  if (total_edges == 0) return 0.0;
  unsigned *src_nodes = malloc(total_edges * sizeof(unsigned));
  unsigned *dest_nodes = malloc(total_edges * sizeof(unsigned));
  double *weights = malloc(total_edges * sizeof(double));
  unsigned *parent = malloc(g->size * sizeof(unsigned));
  unsigned *comp_size = malloc(g->size * sizeof(unsigned));
  if (!src_nodes || !dest_nodes || !weights || !parent || !comp_size) {
    free(src_nodes);
    free(dest_nodes);
    free(weights);
    free(parent);
    free(comp_size);
    return 0.0;
  }
  unsigned edge_idx = 0;
  for (unsigned src = 0; src < g->size; src++)
    for (Edge *e = g->edges[src]; e; e = e->next)
      if (src < e->destination && e->destination < g->size) {
        src_nodes[edge_idx] = src;
        dest_nodes[edge_idx] = e->destination;
        weights[edge_idx] = e->weight;
        edge_idx++;
      }
  for (unsigned v = 0; v < g->size; v++) {
    parent[v] = v;
    comp_size[v] = 1;
  }
  for (unsigned gap = total_edges / 2; gap > 0; gap /= 2)
    for (unsigned i = gap; i < total_edges; i++) {
      double current_w = weights[i];
      unsigned current_u = src_nodes[i];
      unsigned current_v = dest_nodes[i];
      unsigned j = i;
      while (j >= gap && weights[j - gap] > current_w) {
        weights[j] = weights[j - gap];
        src_nodes[j] = src_nodes[j - gap];
        dest_nodes[j] = dest_nodes[j - gap];
        j -= gap;
      }
      weights[j] = current_w;
      src_nodes[j] = current_u;
      dest_nodes[j] = current_v;
    }
  double threshold_weight = 0.0;
  bool threshold_reached = false;
  unsigned giant_component_threshold = g->size / 2;
  for (unsigned i = 0; i < total_edges; i++) {
    unsigned root_u = src_nodes[i];
    while (root_u != parent[root_u]) {
      root_u = parent[root_u];
    }
    unsigned curr_u = src_nodes[i];
    while (curr_u != root_u) {
      unsigned next = parent[curr_u];
      parent[curr_u] = root_u;
      curr_u = next;
    }
    unsigned root_v = dest_nodes[i];
    while (root_v != parent[root_v]) {
      root_v = parent[root_v];
    }
    unsigned curr_v = dest_nodes[i];
    while (curr_v != root_v) {
      unsigned next = parent[curr_v];
      parent[curr_v] = root_v;
      curr_v = next;
    }
    if (root_u != root_v) {
      if (comp_size[root_u] < comp_size[root_v]) {
        unsigned temp = root_u;
        root_u = root_v;
        root_v = temp;
      }
      parent[root_v] = root_u;
      comp_size[root_u] += comp_size[root_v];
      if (comp_size[root_u] >= giant_component_threshold) {
        threshold_weight = weights[i];
        threshold_reached = true;
        break;
      }
    }
  }
  free(src_nodes);
  free(dest_nodes);
  free(weights);
  free(parent);
  free(comp_size);
  return threshold_reached ? threshold_weight : 0;
}

double calculateCorePeripheralScore(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double degrees[g->size] = {};
  double total_weight = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        degrees[v] += e->weight;
        total_weight += e->weight;
      }
  double average_degree = total_weight / g->size;
  bool is_core[g->size];
  for (unsigned v = 0; v < g->size; v++) is_core[v] = degrees[v] > average_degree;
  double score = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        double ideal_weight = 0;
        if (is_core[v] && is_core[e->destination]) {
          ideal_weight = 1;
        } else if (is_core[v] || is_core[e->destination]) {
          ideal_weight = 0.5;
        }
        score += 1 - fabs(e->weight - ideal_weight);
      }
  return score;
}

double calculateSymmetryRatio(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) {
    return 0.0;
  }
  unsigned n = g->size;
  double matrix[n][n] = {};
  for (unsigned v = 0; v < n; v++) {
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination < n) {
        matrix[v][e->destination] = e->weight;
      }
    }
  }
  double q[n][n];
  double r[n][n];
  for (unsigned iteration = 0; iteration < 100; iteration++) {
    for (unsigned u = 0; u < n; u++) {
      for (unsigned v = 0; v < n; v++) {
        q[u][v] = 0.0;
        r[u][v] = 0.0;
      }
    }
    for (unsigned v = 0; v < n; v++) {
      for (unsigned u = 0; u < n; u++) {
        q[u][v] = matrix[u][v];
      }
      for (unsigned u = 0; u < v; u++) {
        double dot = 0.0;
        for (unsigned w = 0; w < n; w++) {
          dot += matrix[w][v] * q[w][u];
        }
        r[u][v] = dot;
        for (unsigned w = 0; w < n; w++) {
          q[w][v] -= r[u][v] * q[w][u];
        }
      }
      double norm = 0.0;
      for (unsigned w = 0; w < n; w++) {
        norm += q[w][v] * q[w][v];
      }
      norm = sqrt(norm);
      r[v][v] = norm;
      if (norm > 1e-9) {
        for (unsigned w = 0; w < n; w++) {
          q[w][v] /= norm;
        }
      }
    }
    for (unsigned u = 0; u < n; u++) {
      for (unsigned v = 0; v < n; v++) {
        double sum = 0.0;
        for (unsigned w = 0; w < n; w++) {
          sum += r[u][w] * q[w][v];
        }
        matrix[u][v] = sum;
      }
    }
  }
  double eigenvalues[n];
  bool visited[n];
  for (unsigned u = 0; u < n; u++) {
    eigenvalues[u] = matrix[u][u];
    visited[u] = false;
  }
  unsigned unique_count = 0;
  for (unsigned u = 0; u < n; u++) {
    if (!visited[u]) {
      unique_count++;
      for (unsigned j = u + 1; j < n; j++) {
        if (fabs(eigenvalues[u] - eigenvalues[j]) < 1e-4) {
          visited[j] = true;
        }
      }
    }
  }
  return (double)unique_count / n;
}

double calculate_vulnerability_index(const Graph *g) {
  if (!g || g->size <= 1) return NAN;
  bool keep[g->size];
  for (unsigned v = 0; v < g->size; v++) keep[v] = true;
  double base = calculate_subgraph_efficiency(g, keep);
  double maximum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    keep[v] = false;
    double vulnerability = 1 - calculate_subgraph_efficiency(g, keep) / base;
    if (vulnerability > maximum) maximum = vulnerability;
    keep[v] = true;
  }
  return maximum;
}

static void calculate_graph_tenacity_recursive(const Graph *graph, bool *set, unsigned vertex, unsigned removed, double *minimum) {
  if (vertex >= graph->size) {
    unsigned components = count_subgraph_components(graph, set);
    if (components > 1) {
      unsigned maximum = calculate_subgraph_maximum_component_size(graph, set);
      double score = ((double)removed + maximum) / components;
      if (score < *minimum) *minimum = score;
    }
    return;
  }
  set[vertex] = false;
  calculate_graph_tenacity_recursive(graph, set, vertex + 1, removed + 1, minimum);
  set[vertex] = true;
  calculate_graph_tenacity_recursive(graph, set, vertex + 1, removed, minimum);
}

double calculate_graph_tenacity(const Graph *graph) {
  if (!graph || graph->size == 0) return 0;
  bool set[graph->size];
  double minimum = INFINITY;
  calculate_graph_tenacity_recursive(graph, set, 0, 0, &minimum);
  return minimum;
}

static double calculate_scattering_number_recursive(const Graph *g, bool *set, unsigned v, unsigned removed) {
  if (v >= g->size) {
    unsigned components = count_subgraph_components(g, set);
    return (double)components - removed;
  }
  set[v] = false;
  double without = calculate_scattering_number_recursive(g, set, v + 1, removed + 1);
  set[v] = true;
  double with = calculate_scattering_number_recursive(g, set, v + 1, removed);
  return without > with ? without : with;
}

double calculate_scattering_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  bool set[g->size];
  return calculate_scattering_number_recursive(g, set, 0, 0);
}

double calculate_estrada_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double A[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        A[u][e->destination] += e->weight;
  double T[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    T[u][u] = 1;
  double index = g->size;
  for (int k = 1; k < 50; k++) {
    double next[g->size][g->size] = {};
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        for (unsigned w = 0; w < g->size; w++)
          next[u][v] += T[u][w] * A[w][v] / k;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        T[u][v] = next[u][v];
    for (unsigned u = 0; u < g->size; u++)
      index += next[u][u];
  }
  return index;
}

double calculate_balaban_j_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double d[g->size][g->size], D[g->size], M = 0, sum = 0;
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++)
      d[u][v] = u == v ? 0 : INFINITY;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        d[u][e->destination] = e->weight;
  }
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (d[u][w] + d[w][v] < d[u][v])
          d[u][v] = d[u][w] + d[w][v];
  for (unsigned u = 0; u < g->size; u++) {
    D[u] = 0;
    for (unsigned v = 0; v < g->size; v++)
      D[u] += d[u][v];
  }
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) {
        M++;
        sum += 1 / sqrt(D[u] * D[e->destination]);
      }
  if (M + 2 <= g->size) return 0;
  return (M / (M - g->size + 2)) * sum;
}

double calculate_von_neumann_entropy(const Graph *g) {
  if (!g || g->size <= 1 || !g->edges) return 0;
  double L[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && u != e->destination)
        L[u][e->destination] += e->weight;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++) {
      double average = (L[u][v] + L[v][u]) / 2;
      L[u][v] = average;
      L[v][u] = average;
    }
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v) {
        L[u][u] += L[u][v];
        L[u][v] = -L[u][v];
      }
  double trace_L = 0;
  for (unsigned u = 0; u < g->size; u++) trace_L += L[u][u];
  if (trace_L <= 1e-12) return 0;
  double Q[g->size][g->size];
  double R[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      L[u][v] /= trace_L;
  for (unsigned i = 0; i < 500; i++) {
    for (unsigned v = 0; v < g->size; v++) {
      for (unsigned u = 0; u < g->size; u++) {
        Q[u][v] = L[u][v];
        R[u][v] = 0;
      }
      for (unsigned w = 0; w < v; w++) {
        double dot = 0;
        for (unsigned u = 0; u < g->size; u++) dot += L[u][v] * Q[u][w];
        R[w][v] = dot;
        for (unsigned u = 0; u < g->size; u++) Q[u][v] -= dot * Q[u][w];
      }
      double norm = 0;
      for (unsigned u = 0; u < g->size; u++) norm += Q[u][v] * Q[u][v];
      norm = sqrt(norm);
      R[v][v] = norm;
      if (norm > 1e-12)
        for (unsigned u = 0; u < g->size; u++)
          Q[u][v] /= norm;
    }
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++) {
        double sum = 0;
        for (unsigned w = 0; w < g->size; w++) sum += R[u][w] * Q[w][v];
        L[u][v] = sum;
      }
  }
  double entropy = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (L[u][u] > 1e-12)
      entropy -= L[u][u] * log(L[u][u]);
  return entropy;
}

double calculateWeightedEccentricity(const Graph *g, unsigned v) {
  if (!g || v >= g->size) return -INFINITY;
  double *distance = calculateWeightedDistances(g, v);
  if (!distance) return -INFINITY;
  double eccentricity = -INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    if (distance[u] > eccentricity)
      eccentricity = distance[u];
  free(distance);
  return eccentricity;
}

double getNormalizedInDegree(const Graph *g, unsigned v) {
  if (!g || g->size < 2) return 0;
  return (double)getInDegree(g, v) / (g->size - 1);
}

double getNormalizedOutDegree(const Graph *g, unsigned v) {
  if (!g || g->size < 2) return 0;
  return (double)get_out_degree(g, v) / (g->size - 1);
}

double calculateLocalClusteringCoefficient(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size || get_out_degree(g, v) < 2) return 0;
  unsigned edges = 0;
  for (const Edge *e1 = g->edges[v]; e1; e1 = e1->next)
    for (const Edge *e2 = g->edges[v]; e2; e2 = e2->next)
      if (has_directed_edge(g, e1->destination, e2->destination))
        edges++;
  return (double)edges / get_out_degree(g, v) / (get_out_degree(g, v) - 1);
}

double sum_in_weights(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  double total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == u)
        total += e->weight;
  return total;
}

double sum_out_weights(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  double total = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    total += e->weight;
  return total;
}

static double vertex_flow_vitality_dfs(unsigned n, double res[n][n], unsigned u, unsigned sink, double flow, bool visited[n]) {
  if (u == sink) return flow;
  visited[u] = true;
  for (unsigned v = 0; v < n; v++)
    if (!visited[v] && res[u][v] > 0.0) {
      double min_cap = flow < res[u][v] ? flow : res[u][v];
      double pushed = vertex_flow_vitality_dfs(n, res, v, sink, min_cap, visited);
      if (pushed > 1e-9) {
        res[u][v] -= pushed;
        res[v][u] += pushed;
        return pushed;
      }
    }
  return 0.0;
}

static double vertex_flow_vitality_max_flow(const Graph *g, unsigned skip_vertex) {
  unsigned n = g->size;
  double res[n][n] = {};
  for (unsigned u = 0; u < n; u++)
    if (u != skip_vertex)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination != skip_vertex && e->destination < g->size && e->weight > 0.0)
          res[u][e->destination] += e->weight;
  unsigned source = 0;
  unsigned sink = n - 1;
  double total_flow = 0.0;
  while (true) {
    bool visited[n] = {};
    double pushed = vertex_flow_vitality_dfs(n, res, source, sink, 1e9, visited);
    if (pushed <= 1e-9) break;
    total_flow += pushed;
  }
  return total_flow;
}

double calculate_vertex_flow_vitality(const Graph *g, unsigned v) {
  if (!g || g->size < 2 || !g->edges || v >= g->size) return 0.0;
  unsigned source = 0;
  unsigned sink = g->size - 1;
  unsigned no_skip = -1;
  double orig_flow = vertex_flow_vitality_max_flow(g, no_skip);
  if (v == source || v == sink) return orig_flow;
  double mod_flow = vertex_flow_vitality_max_flow(g, v);
  return orig_flow - mod_flow;
}

double calculate_burts_constraint(const Graph *g, unsigned u) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    double p = calculate_direct_investment(g, u, v) + calculate_indirect_investment(g, u, v);
    sum += p * p;
  }
  return sum;
}

double calculate_local_efficiency(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  bool neighbor[g->size] = {};
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != v)
      neighbor[e->destination] = true;
  unsigned neighbor_count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (neighbor[v])
      neighbor_count++;
  if (neighbor_count < 2) return 0;
  unsigned i = 0;
  unsigned neighbors[neighbor_count];
  for (unsigned v = 0; v < g->size; v++)
    if (neighbor[v])
      neighbors[i++] = v;
  double distance[neighbor_count][neighbor_count];
  for (unsigned i = 0; i < neighbor_count; i++)
    for (unsigned j = 0; j < neighbor_count; j++)
      distance[i][j] = i == j ? 0 : INFINITY;
  for (unsigned i = 0; i < neighbor_count; i++)
    for (Edge *e = g->edges[neighbors[i]]; e; e = e->next)
      for (unsigned j = 0; j < neighbor_count; j++)
        if (e->destination == neighbors[j] && e->weight > 0 && e->weight < distance[i][j])
          distance[i][j] = e->weight;
  for (unsigned k = 0; k < neighbor_count; k++)
    for (unsigned i = 0; i < neighbor_count; i++)
      for (unsigned j = 0; j < neighbor_count; j++)
        if (distance[i][k] + distance[k][j] < distance[i][j])
          distance[i][j] = distance[i][k] + distance[k][j];
  double efficiency_sum = 0;
  for (unsigned i = 0; i < neighbor_count; i++)
    for (unsigned j = 0; j < neighbor_count; j++)
      if (distance[i][j] > 0 && distance[i][j] < INFINITY)
        efficiency_sum += 1 / distance[i][j];
  return efficiency_sum / neighbor_count / (neighbor_count - 1);
}

double get_weight(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      sum += e->weight;
  return sum;
}

double calculate_weighted_distance(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return INFINITY;
  double distance[g->size];
  for (unsigned w = 0; w < g->size; w++) distance[w] = INFINITY;
  distance[u] = 0;
  for (unsigned i = 0; i < g->size; i++)
    for (unsigned w = 0; w < g->size; w++)
      if (distance[w] < INFINITY)
        for (Edge *e = g->edges[w]; e; e = e->next)
          if (e->destination < g->size && distance[w] + e->weight < distance[e->destination])
            distance[e->destination] = distance[w] + e->weight;
  for (unsigned i = 0; i < g->size; i++)
    for (unsigned w = 0; w < g->size; w++)
      if (distance[w] < INFINITY)
        for (Edge *e = g->edges[w]; e; e = e->next)
          if (e->destination < g->size && distance[w] + e->weight < distance[e->destination])
            distance[e->destination] = -INFINITY;
  return distance[v];
}

double calculateEdmondsKarpMaximumFlow(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return 0;
  const unsigned n = g->size;
  double (*residualCapacity)[n] = calloc(1, sizeof(double[n][n]));
  unsigned *parent = malloc(n * sizeof(unsigned));
  unsigned *queue = malloc(n * sizeof(unsigned));
  if (!residualCapacity || !parent || !queue) {
    free(residualCapacity);
    free(parent);
    free(queue);
    return 0;
  }
  for (unsigned i = 0; i < n; i++)
    for (Edge *e = g->edges[i]; e; e = e->next)
      if (e->destination < n)
        residualCapacity[i][e->destination] += e->weight;
  double maxFlow = 0;
  while (true) {
    for (unsigned i = 0; i < n; i++) parent[i] = n;
    unsigned head = 0, tail = 0;
    queue[tail++] = u;
    parent[u] = u;
    while (head < tail) {
      unsigned i = queue[head++];
      for (unsigned j = 0; j < n; j++)
        if (parent[j] == n && residualCapacity[i][j] > 0) {
          parent[j] = i;
          queue[tail++] = j;
          if (j == v) break;
        }
      if (parent[v] != n) break;
    }
    if (parent[v] == n) break;
    double pathFlow = DBL_MAX;
    for (unsigned j = v; j != u; j = parent[j]) {
      unsigned i = parent[j];
      if (residualCapacity[i][j] < pathFlow) pathFlow = residualCapacity[i][j];
    }
    for (unsigned j = v; j != u; j = parent[j]) {
      unsigned i = parent[j];
      residualCapacity[i][j] -= pathFlow;
      residualCapacity[j][i] += pathFlow;
    }
    maxFlow += pathFlow;
  }
  free(parent);
  free(queue);
  free(residualCapacity);
  return maxFlow;
}

double calculate_direct_investment(const Graph *g, unsigned u, unsigned v) {
  if (u == v) return 0;
  double total = sum_out_weights(g, u);
  return total > 0 ? get_weight(g, u, v) / total : 0;
}

double calculate_indirect_investment(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (unsigned w = 0; w < g->size; w++)
    sum += calculate_direct_investment(g, u, w) * calculate_direct_investment(g, w, v);
  return sum;
}

double calculate_hitting_time(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return INFINITY;
  if (u == v) return 0;
  double A[g->size][g->size], B[g->size];
  for (unsigned i = 0; i < g->size; i++) {
    for (unsigned j = 0; j < g->size; j++) A[i][j] = i == j ? 1 : 0;
    if (i == v) {
      B[i] = 0;
      continue;
    }
    B[i] = 1;
    double sum = 0;
    for (Edge *e = g->edges[i]; e; e = e->next) sum += e->weight;
    if (sum > 0) {
      for (Edge *e = g->edges[i]; e; e = e->next)
        if (e->destination < g->size && e->weight > 0)
          A[i][e->destination] -= e->weight / sum;
    } else {
      A[i][i] -= 1;
    }
  }
  for (unsigned i = 0; i < g->size; i++) {
    if (fabs(A[i][i]) < 1e-12)
      for (unsigned k = i + 1; k < g->size; k++)
        if (fabs(A[k][i]) > 1e-12) {
          for (unsigned j = 0; j < g->size; j++) {
            double t = A[i][j];
            A[i][j] = A[k][j];
            A[k][j] = t;
          }
          double t = B[i];
          B[i] = B[k];
          B[k] = t;
          break;
        }
    double pivot = A[i][i];
    if (fabs(pivot) < 1e-12) continue;
    for (unsigned j = 0; j < g->size; j++) A[i][j] /= pivot;
    B[i] /= pivot;
    for (unsigned k = 0; k < g->size; k++) {
      if (k == i) continue;
      double factor = A[k][i];
      for (unsigned j = 0; j < g->size; j++) A[k][j] -= factor * A[i][j];
      B[k] -= factor * B[i];
    }
  }
  return (fabs(A[u][u]) < 1e-12) ? INFINITY : B[u];
}

double calculate_commute_time(const Graph *g, unsigned u, unsigned v) {
  return calculate_hitting_time(g, u, v) + calculate_hitting_time(g, v, u);
}

double calculate_cosine_similarity(const Graph *g, unsigned u, unsigned v) {
  if (!g || g->size == 0 || !g->edges || u >= g->size || v >= g->size) return NAN;
  double prof_u[g->size] = {};
  double prof_v[g->size] = {};
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size)
      prof_u[e->destination] += e->weight;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size)
      prof_v[e->destination] += e->weight;
  double dot = 0;
  double norm_u = 0;
  double norm_v = 0;
  for (unsigned w = 0; w < g->size; w++) {
    dot += prof_u[w] * prof_v[w];
    norm_u += prof_u[w] * prof_u[w];
    norm_v += prof_v[w] * prof_v[w];
  }
  double denom = sqrt(norm_u) * sqrt(norm_v);
  return denom == 0 ? NAN : dot / denom;
}

double calculateSubgraphDensity(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return 0;
  unsigned vertices = 0;
  unsigned edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v]) {
      vertices++;
      for (const Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          edges++;
    }
  if (vertices < 2) return 0;
  return (double)edges / vertices / (vertices - 1);
}

double calculateConductance(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return 0;
  double cut_weight = 0, volume_set = 0, volume_complement = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        if (set[u])
          volume_set += e->weight;
        else
          volume_complement += e->weight;
        if (set[u] && !set[e->destination]) cut_weight += e->weight;
      }
  double min_volume = volume_set <= volume_complement ? volume_set : volume_complement;
  if (min_volume == 0) return 0;
  return cut_weight / min_volume;
}

double calculateNormalizedCut(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return 0;
  double volume_a = 0;
  double volume_b = 0;
  double cut_weight = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        if (set[v]) volume_a += e->weight;
        else volume_b += e->weight;
        if (set[e->destination]) volume_a += e->weight;
        else volume_b += e->weight;
        if (set[v] != set[e->destination]) cut_weight += e->weight;
      }
  double term_a = volume_a > 0 ? cut_weight / volume_a : 0;
  double term_b = volume_b > 0 ? cut_weight / volume_b : 0;
  return term_a + term_b;
}

double calculate_subgraph_efficiency(const Graph *g, const bool *set) {
  if (!g || !g->edges) return 0;
  double distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && set[e->destination] && e->weight > 0 && e->weight < distance[u][e->destination])
          distance[u][e->destination] = e->weight;
  for (unsigned w = 0; w < g->size; w++)
    if (set[w])
      for (unsigned u = 0; u < g->size; u++)
        if (set[u])
          for (unsigned v = 0; v < g->size; v++)
            if (set[v] && distance[u][w] + distance[w][v] < distance[u][v])
                distance[u][v] = distance[u][w] + distance[w][v];
  double sum = 0;
  unsigned pairs = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (unsigned v = 0; v < g->size; v++)
        if (set[v] && u != v) {
          sum += 1 / distance[u][v];
          pairs++;
        }
  return pairs > 0 ? sum / pairs : 0;
}

double calculateModularity(const Graph *g, const unsigned *partition) {
  if (!g || !partition || g->size == 0) return 0;
  double *in = calloc(g->size, sizeof(double));
  double *out = calloc(g->size, sizeof(double));
  if (!in || !out) {
    free(in);
    free(out);
    return 0;
  }
  double total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        out[v] += e->weight;
        in[e->destination] += e->weight;
        total += e->weight;
      }
  if (total <= DBL_EPSILON) {
    free(in);
    free(out);
    return 0;
  }
  double actual = 0;
  double expected = 0;
  for (unsigned u = 0; u < g->size; u++) {
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && partition[e->destination] == partition[u])
        actual += e->weight;
    for (unsigned v = 0; v < g->size; v++)
      if (partition[v] == partition[u])
        expected += out[u] * in[v] / total;
  }
  free(in);
  free(out);
  return (actual - expected) / total;
}

double calculatePathWeight(const Graph *g, const unsigned *path, unsigned length) {
  if (!path) return 0;
  double weight = 0;
  for (unsigned i = 1; i < length; i++) weight += get_weight(g, path[i - 1], path[i]);
  return weight;
}



[[nodiscard]] double *calculate_degree_centrality(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      centrality[v] += e->weight;
  return centrality;
}

[[nodiscard]] double *calculateClosenessCentrality(const Graph *g) {
  if (!g) return nullptr;
  double **distance = create_distance_matrix_by_floyd_warshall(g);
  double *centrality = calloc(g->size, sizeof(double));
  if (!distance || !centrality) {
    freeMatrix(distance, g->size);
    free(centrality);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) {
    double total = 0;
    unsigned count = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && distance[u][v] != INFINITY) {
        total += distance[u][v];
        count++;
      }
    if (total > 0)
      centrality[u] = (double) count * count / total / (g->size - 1);
    else
      centrality[u] = 0;
  }
  freeMatrix(distance, g->size);
  return centrality;
}

[[nodiscard]] double *calculateBetweennessCentrality(const Graph *g) {
  if (!is_valid(g) || hasNegativeWeights(g)) return nullptr;
  unsigned n = g->size;
  double *c = calloc(n, sizeof(double));
  if (!c || !n) return c;
  double d[n][n], p[n][n];
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++) {
      d[u][v] = u == v ? 0 : INFINITY;
      p[u][v] = u == v;
    }
  for (unsigned u = 0; u < n; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->weight < d[u][e->destination]) {
        d[u][e->destination] = e->weight;
        p[u][e->destination] = 1;
      }
  for (unsigned w = 0; w < n; w++)
    for (unsigned u = 0; u < n; u++)
      for (unsigned v = 0; v < n; v++) {
        double t = d[u][w] + d[w][v];
        if (t < d[u][v] - 1e-9) {
          d[u][v] = t;
          p[u][v] = p[u][w] * p[w][v];
        } else if (t == d[u][v] && w != u && w != v && d[u][v] < INFINITY) {
          p[u][v] += p[u][w] * p[w][v];
        }
      }
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      if (u != v && p[u][v] > 0)
        for (unsigned w = 0; w < n; w++)
          if (w != u && w != v && fabs(d[u][w] + d[w][v] - d[u][v]) < 1e-9)
            c[w] += p[u][w] * p[w][v] / p[u][v];
  return c;
}

[[nodiscard]] double *calculateHarmonicCentrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  double distance[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distance[u][v] = u == v ? 0 : INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && e->weight > 0 && e->weight < distance[u][e->destination])
        distance[u][e->destination] = e->weight;
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] + distance[w][v] < distance[u][v])
          distance[u][v] = distance[u][w] + distance[w][v];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        centrality[u] += 1 / distance[u][v];
  return centrality;
}

[[nodiscard]] double *calculateSubgraphCentrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *result = calloc(g->size, sizeof(double));
  if (!result) return nullptr;
  double A[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        A[u][e->destination] += e->weight;
  double Ak[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      Ak[u][v] = u == v ? 1 : 0;
  for (unsigned v = 0; v < g->size; v++) result[v] += Ak[v][v];
  double factorial = 1;
  double next_Ak[g->size][g->size];
  for (unsigned k = 1; k <= 20; k++) {
    factorial *= k;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++) {
        double sum = 0;
        for (unsigned w = 0; w < g->size; w++) sum += Ak[u][w] * A[w][v];
        next_Ak[u][v] = sum;
      }
    for (unsigned u = 0; u < g->size; u++) {
      for (unsigned v = 0; v < g->size; v++) Ak[u][v] = next_Ak[u][v];
      result[u] += Ak[u][u] / factorial;
    }
  }
  return result;
}

[[nodiscard]] double *calculateLoadCentrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  for (unsigned s = 0; s < g->size; s++) {
    bool visited[g->size] = {};
    double distance[g->size];
    for (unsigned u = 0; u < g->size; u++) distance[u] = INFINITY;
    distance[s] = 0;
    double sigma[g->size] = {};
    sigma[s] = 1;
    unsigned stack[g->size], top = 0;
    while (true) {
      unsigned u = g->size;
      double minimum_distance = INFINITY;
      for (unsigned v = 0; v < g->size; v++)
        if (!visited[v] && distance[v] < minimum_distance) {
          minimum_distance = distance[v];
          u = v;
        }
      if (u == g->size) break;
      visited[u] = true;
      stack[top++] = u;
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && e->weight > 0) {
          if (distance[u] + e->weight < distance[e->destination]) {
            distance[e->destination] = distance[u] + e->weight;
            sigma[e->destination] = sigma[u];
          } else if (distance[u] + e->weight == distance[e->destination]) {
            sigma[e->destination] += sigma[u];
          }
        }
    }
    double delta[g->size] = {};
    while (top > 0) {
      unsigned u = stack[--top];
      if (distance[u] < INFINITY)
        for (unsigned v = 0; v < g->size; v++)
          if (distance[v] < INFINITY)
            for (Edge *e = g->edges[v]; e; e = e->next)
              if (e->destination == u && e->weight > 0 && fabs((distance[v] + e->weight) - distance[u]) < 1e-9 && sigma[u] > 0)
                delta[v] += (sigma[v] / sigma[u]) * (1 + delta[u]);
      if (u != s) centrality[u] += delta[u];
    }
  }
  return centrality;
}

[[nodiscard]] double *calculate_information_centrality(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return nullptr;
  double matrix[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++) matrix[u][v] = 1;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size && e->weight > 0) {
        matrix[u][e->destination] -= 1 / e->weight;
        matrix[u][u] += 1 / e->weight;
      }
  }
  for (unsigned w = 0; w < g->size; w++) {
    double pivot = matrix[w][w];
    if (fabs(pivot) < 1e-9) return nullptr;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (u != w && v != w)
          matrix[u][v] -= matrix[u][w] * matrix[w][v] / pivot;
    for (unsigned u = 0; u < g->size; u++)
      if (u != w) {
        matrix[u][w] /= -pivot;
        matrix[w][u] /= pivot;
      }
    matrix[w][w] = 1 / pivot;
  }
  double trace = 0;
  for (unsigned u = 0; u < g->size; u++) trace += matrix[u][u];
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  for (unsigned u = 0; u < g->size; u++) {
    double row = 0;
    for (unsigned v = 0; v < g->size; v++) row += matrix[u][v];
    double denominator = matrix[u][u] * g->size + trace - 2 * row;
    if (denominator < 1e-9) {
      free(centrality);
      return nullptr;
    }
    centrality[u] = g->size / denominator;
  }
  return centrality;
}

[[nodiscard]] double *calculate_eigenvector_centrality(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return nullptr;
  double *vector = malloc(graph->size * sizeof(double));
  if (!vector) return nullptr;
  for (unsigned index = 0; index < graph->size; index++)
    vector[index] = 1;
  double tolerance = 1e-6;
  double error = 1;
  unsigned iteration = 0;
  while (error > tolerance && iteration++ < 1000) {
    double norm = 0;
    double temporary[graph->size] = {};
    for (unsigned source = 0; source < graph->size; source++)
      for (Edge *edge = graph->edges[source]; edge; edge = edge->next)
        if (edge->destination < graph->size && edge->weight > 0)
          temporary[edge->destination] += vector[source] * edge->weight;
    for (unsigned source = 0; source < graph->size; source++) {
      temporary[source] = (temporary[source] + vector[source]) / 2;
      norm += temporary[source] * temporary[source];
    }
    norm = sqrt(norm);
    error = 0;
    for (unsigned source = 0; source < graph->size; source++) {
      double next = temporary[source] / norm;
      double difference = fabs(next - vector[source]);
      if (difference > error) error = difference;
      vector[source] = next;
    }
  }
  return vector;
}

[[nodiscard]] double *calculate_random_walk_betweenness_centrality(const Graph *graph) {
  if (!graph || graph->size < 2 || !graph->edges) return nullptr;
  unsigned size = graph->size;
  double *result = calloc(size, sizeof(double));
  if (!result) return nullptr;
  double matrix[size][size + 1], voltage[size];
  for (unsigned source = 0; source < size; source++) {
    for (unsigned target = 0; target < size; target++) {
      if (source == target) continue;
      for (unsigned row = 0; row < size; row++) {
        for (unsigned column = 0; column <= size; column++) matrix[row][column] = 0.0;
        if (row == target) {
          matrix[row][row] = 1.0;
          continue;
        }
        for (Edge *edge = graph->edges[row]; edge; edge = edge->next)
          if (edge->destination < size) {
            matrix[row][row] += edge->weight;
            matrix[row][edge->destination] -= edge->weight;
          }
        if (row == source) matrix[row][size] = 1.0;
      }
      for (unsigned pivot = 0; pivot < size; pivot++) {
        if (fabs(matrix[pivot][pivot]) < 1e-12) {
          free(result);
          return nullptr;
        }
        for (unsigned row = pivot + 1; row < size; row++) {
          double factor = matrix[row][pivot] / matrix[pivot][pivot];
          for (unsigned column = pivot; column <= size; column++) matrix[row][column] -= factor * matrix[pivot][column];
        }
      }
      for (int row = size - 1; row >= 0; row--) {
        double sum = matrix[row][size];
        for (unsigned column = row + 1; column < size; column++) sum -= matrix[row][column] * voltage[column];
        voltage[row] = sum / matrix[row][row];
      }
      for (unsigned vertex = 0; vertex < size; vertex++) {
        if (vertex == source || vertex == target) {
          result[vertex] += 1.0;
          continue;
        }
        double current = 0.0;
        for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
          if (edge->destination < size)
            current += edge->weight * fabs(voltage[vertex] - voltage[edge->destination]);
        result[vertex] += 0.5 * current;
      }
    }
  }
  for (unsigned vertex = 0; vertex < size; vertex++) result[vertex] /= size * (size - 1);
  return result;
}

[[nodiscard]] double *calculate_coreness_centrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *coreness = malloc(g->size * sizeof(double));
  if (!coreness) return nullptr;
  bool removed[g->size] = {};
  double current_core_level = 0;
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minimum_vertex = g->size;
    double minimum_degree = INFINITY;
    for (unsigned v = 0; v < g->size; v++) {
      if (removed[v]) continue;
      double current_degree = 0;
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && !isnan(e->weight) && !removed[e->destination])
          current_degree += e->weight;
      if (minimum_vertex == g->size || current_degree < minimum_degree) {
        minimum_degree = current_degree;
        minimum_vertex = v;
      }
    }
    if (minimum_vertex == g->size) break;
    if (minimum_degree > current_core_level) current_core_level = minimum_degree;
    coreness[minimum_vertex] = current_core_level;
    removed[minimum_vertex] = true;
  }
  return coreness;
}

[[nodiscard]] double *calculate_pagerank_centrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned n = g->size;
  double *rank = malloc(n * sizeof(double));
  if (!rank) return nullptr;
  double buffer[2][n];
  double out_weight_sum[n] = {};
  for (unsigned v = 0; v < n; v++) {
    buffer[0][v] = 1.0 / n;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < n && e->weight > 0.0)
        out_weight_sum[v] += e->weight;
  }
  const double d = 0.85;
  const int iterations = 100;
  for (int i = 0; i < iterations; i++) {
    int source = i % 2;
    int destination = 1 - source;
    for (unsigned u = 0; u < n; u++) buffer[destination][u] = (1.0 - d) / n;
    for (unsigned u = 0; u < n; u++) {
      if (out_weight_sum[u] > 0.0) {
        for (Edge *e = g->edges[u]; e; e = e->next) {
          if (e->destination < n && e->weight > 0.0)
            buffer[destination][e->destination] += d * buffer[source][u] * (e->weight / out_weight_sum[u]);
        }
      } else {
        for (unsigned v = 0; v < n; v++) buffer[destination][v] += d * buffer[source][u] / n;
      }
    }
  }
  for (unsigned v = 0; v < n; v++) rank[v] = buffer[iterations % 2][v];
  return rank;
}

[[nodiscard]] double *calculate_normalized_laplacian_spectrum(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  double *spectrum = malloc(g->size * sizeof(double));
  if (g->size == 0 || !spectrum) return spectrum;
  double degrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      degrees[v] += e->weight;
  double matrix[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (degrees[v] > 0) {
      matrix[v][v] = 1;
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && degrees[e->destination] > 0)
          matrix[v][e->destination] = -e->weight / sqrt(degrees[v] * degrees[e->destination]);
    }
  unsigned m = g->size;
  while (m > 1) {
    if (fabs(matrix[m - 1][m - 2]) < 1e-9) {
      m--;
      continue;
    }
    double shift = matrix[m - 1][m - 1];
    double Q[m][m];
    double R[m][m] = {};
    for (unsigned u = 0; u < m; u++)
      for (unsigned v = 0; v < m; v++) {
        Q[u][v] = matrix[u][v];
        if (u == v) Q[u][v] -= shift;
      }
    for (unsigned w = 0; w < m; w++) {
      for (unsigned u = 0; u < m; u++) R[w][w] += Q[u][w] * Q[u][w];
      R[w][w] = sqrt(R[w][w]);
      if (R[w][w] > 1e-12)
        for (unsigned u = 0; u < m; u++)
          Q[u][w] /= R[w][w];
      for (unsigned v = w + 1; v < m; v++) {
        for (unsigned u = 0; u < m; u++) R[w][v] += Q[u][w] * Q[u][v];
        for (unsigned u = 0; u < m; u++) Q[u][v] -= R[w][v] * Q[u][w];
      }
    }
    for (unsigned u = 0; u < m; u++)
      for (unsigned v = 0; v < m; v++) {
        double sum = 0;
        for (unsigned k = u; k < m; k++) sum += R[u][k] * Q[k][v];
        matrix[u][v] = sum + (u == v ? shift : 0);
      }
  }
  for (unsigned v = 0; v < g->size; v++) spectrum[v] = matrix[v][v];
  for (unsigned u = 0; u < g->size - 1; u++) {
    unsigned minimum_v = u;
    for (unsigned v = u + 1; v < g->size; v++)
      if (spectrum[v] < spectrum[minimum_v])
        minimum_v = v;
    if (minimum_v != u) {
      double temporary = spectrum[u];
      spectrum[u] = spectrum[minimum_v];
      spectrum[minimum_v] = temporary;
    }
  }
  return spectrum;
}

[[nodiscard]] double *calculate_distance_laplacian_spectrum(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  double *spectrum = malloc(g->size * sizeof(double));
  if (g->size == 0 || !spectrum) return spectrum;
  double D[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      D[u][v] = u == v ? 0 : INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && e->weight < D[u][e->destination]) {
        D[u][e->destination] = e->weight;
        D[e->destination][u] = e->weight;
      }
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++) {
        double dist = D[u][w] + D[w][v];
        if (dist < D[u][v]) D[u][v] = dist;
      }
  double LD[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++) {
    double row_sum = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (D[u][v] < INFINITY)
        row_sum += D[u][v];
    for (unsigned v = 0; v < g->size; v++)
      if (u == v)
        LD[u][v] = row_sum;
      else
        LD[u][v] = D[u][v] < INFINITY ? -D[u][v] : 0;
  }
  unsigned max_iterations = 1000;
  for (unsigned iter = 0; iter < max_iterations; iter++) {
    unsigned p = 0, q = 1;
    double max_offdiag = 0;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = u + 1; v < g->size; v++)
        if (fabs(LD[u][v]) > max_offdiag) {
          max_offdiag = fabs(LD[u][v]);
          p = u;
          q = v;
        }
    if (max_offdiag < 1e-12) break;
    double theta = (LD[q][q] - LD[p][p]) / (2 * LD[p][q]);
    double t = theta >= 0 ? 1 / (theta + sqrt(1 + theta * theta)) : -1 / (-theta + sqrt(1 + theta * theta));
    double c = 1 / sqrt(1 + t * t);
    double s = t * c;
    double l_pp = LD[p][p];
    double l_qq = LD[q][q];
    double l_pq = LD[p][q];
    LD[p][p] = c * c * l_pp - 2 * s * c * l_pq + s * s * l_qq;
    LD[q][q] = s * s * l_pp + 2 * s * c * l_pq + c * c * l_qq;
    LD[p][q] = 0;
    LD[q][p] = 0;
    for (unsigned u = 0; u < g->size; u++)
      if (u != p && u != q) {
        double l_up = LD[u][p];
        double l_uq = LD[u][q];
        LD[u][p] = c * l_up - s * l_uq;
        LD[p][u] = LD[u][p];
        LD[u][q] = s * l_up + c * l_uq;
        LD[q][u] = LD[u][q];
      }
  }
  for (unsigned u = 0; u < g->size; u++) spectrum[u] = LD[u][u];
  for (unsigned u = 0; u < g->size - 1; u++) {
    unsigned min_w = u;
    for (unsigned v = u + 1; v < g->size; v++)
      if (spectrum[v] < spectrum[min_w])
        min_w = v;
    double temporary = spectrum[u];
    spectrum[u] = spectrum[min_w];
    spectrum[min_w] = temporary;
  }
  return spectrum;
}

[[nodiscard]] double *calculate_signless_laplacian_spectrum(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  double *spectrum = malloc(g->size * sizeof(double));
  if (g->size == 0 || !spectrum) return spectrum;
  double a[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        a[u][e->destination] += e->weight;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++) {
      double symmetric_weight = (a[u][v] + a[v][u]) / 2;
      a[u][v] = symmetric_weight;
      a[v][u] = symmetric_weight;
    }
  for (unsigned u = 0; u < g->size; u++) {
    double degree = 0;
    for (unsigned v = 0; v < g->size; v++) degree += a[u][v];
    a[u][u] += degree;
  }
  unsigned max_iterations = 10000;
  double epsilon = 1e-12;
  for (unsigned iter = 0; iter < max_iterations; ++iter) {
    unsigned p = 0, q = 1;
    double max_val = 0;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = u + 1; v < g->size; v++) {
        double val = fabs(a[u][v]);
        if (val > max_val) {
          max_val = val;
          p = u;
          q = v;
        }
      }
    if (max_val < epsilon) break;
    double app = a[p][p];
    double aqq = a[q][q];
    double apq = a[p][q];
    double phi = 0.5 * atan2(2 * apq, aqq - app);
    double c = cos(phi);
    double s = sin(phi);
    for (unsigned u = 0; u < g->size; u++)
      if (u != p && u != q) {
        double a_up = a[u][p];
        double a_uq = a[u][q];
        a[u][p] = c * a_up - s * a_uq;
        a[p][u] = a[u][p];
        a[u][q] = c * a_uq + s * a_up;
        a[q][u] = a[u][q];
      }
    a[p][p] = c * c * app - 2 * s * c * apq + s * s * aqq;
    a[q][q] = s * s * app + 2 * s * c * apq + c * c * aqq;
    a[p][q] = 0;
    a[q][p] = 0;
  }
  for (unsigned u = 0; u < g->size; u++) spectrum[u] = a[u][u];
  for (unsigned u = 1; u < g->size; u++)
    for (unsigned v = 1; v < g->size; v++)
      if (spectrum[v - 1] > spectrum[v]) {
        double temporary = spectrum[v - 1];
        spectrum[v - 1] = spectrum[v];
        spectrum[v] = temporary;
      }
  return spectrum;
}

static void find_minimum_fractional_vertex_cover_recursive(
  const Graph *g, unsigned u, double *current, double sum, double *best, double *limit)
{
  if (sum >= *limit) return;
  if (u >= g->size) {
    if (is_fractional_vertex_cover(g, current)) {
      *limit = sum;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
    return;
  }
  double choices[] = {0.0, 0.5, 1.0};
  for (int v = 0; v < 3; v++) {
    current[u] = choices[v];
    find_minimum_fractional_vertex_cover_recursive(g, u + 1, current, sum + choices[v], best, limit);
  }
}

[[nodiscard]] double *find_minimum_fractional_vertex_cover_by_backtracking(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double *result = calloc(g->size, sizeof(double));
  if (!result) return nullptr;
  double local[g->size];
  double bound = g->size + 1;
  find_minimum_fractional_vertex_cover_recursive(g, 0, local, 0, result, &bound);
  return result;
}

[[nodiscard]] double *find_minimum_fractional_vertex_cover_by_bipartite_matching(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *result = calloc(g->size, sizeof(double));
  if (!result) return nullptr;
  unsigned total = g->size * 2 + 2, source = total - 2, sink = total - 1;
  int capacity[total][total] = {}, flow[total][total] = {};
  unsigned parent[total], queue[total];
  for (unsigned v = 0; v < g->size; v++) {
    capacity[source][v] = 1;
    capacity[v + g->size][sink] = 1;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        capacity[v][e->destination + g->size] = total;
  }
  while (true) {
    for (unsigned index = 0; index < total; index++) parent[index] = total;
    unsigned head = 0, tail = 0;
    queue[tail++] = source;
    parent[source] = source;
    while (head < tail) {
      unsigned current = queue[head++];
      for (unsigned neighbor = 0; neighbor < total; neighbor++)
        if (parent[neighbor] == total && capacity[current][neighbor] > flow[current][neighbor]) {
          parent[neighbor] = current;
          queue[tail++] = neighbor;
        }
    }
    if (parent[sink] == total) break;
    unsigned increment = total;
    for (unsigned vertex = sink; vertex != source; vertex = parent[vertex]) {
      unsigned residual = capacity[parent[vertex]][vertex] - flow[parent[vertex]][vertex];
      if (residual < increment) increment = residual;
    }
    for (unsigned vertex = sink; vertex != source; vertex = parent[vertex]) {
      flow[parent[vertex]][vertex] += increment;
      flow[vertex][parent[vertex]] -= increment;
    }
  }
  for (unsigned vertex = 0; vertex < g->size; vertex++) {
    double left = parent[vertex] == total ? 0.5 : 0.0;
    double right = parent[vertex + g->size] != total ? 0.5 : 0.0;
    result[vertex] = left + right;
  }
  return result;
}

[[nodiscard]] double *calculateBellmanFord(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  double *distance = malloc(g->size * sizeof(double));
  if (!distance) return nullptr;
  for (unsigned u = 0; u < g->size; u++) distance[u] = INFINITY;
  distance[v] = 0;
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned u = 0; u < g->size; u++)
      for (const Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && distance[u] + e->weight < distance[e->destination])
          distance[e->destination] = distance[u] + e->weight;
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned u = 0; u < g->size; u++)
      for (const Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && distance[u] + e->weight < distance[e->destination])
          distance[e->destination] = -INFINITY;
  return distance;
}

[[nodiscard]] double *calculateWeightedDistances(const Graph *g, unsigned v) {
  if (!is_valid(g) || hasNegativeWeights(g) || v >= g->size) return nullptr;
  bool *visited = calloc(g->size, sizeof(bool));
  double *distances = malloc(g->size * sizeof(double));
  if (!visited || !distances) {
    free(visited);
    free(distances);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) distances[u] = INFINITY;
  distances[v] = 0;
  while (true) {
    visited[v] = true;
    for (const Edge *e = g->edges[v]; e; e = e->next)
      if (!visited[e->destination] && distances[v] + e->weight < distances[e->destination])
        distances[e->destination] = distances[v] + e->weight;
    double minimum = INFINITY;
    for (unsigned u = 0; u < g->size; u++)
      if (!visited[u] && distances[u] < minimum) {
        minimum = distances[u];
        v = u;
      }
    if (minimum == INFINITY) break;
  }
  free(visited);
  return distances;
}



[[nodiscard]] double (*calculateGraphLayout(const Graph *g, unsigned iterations))[2] {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double (*displacement)[2] = malloc(g->size * sizeof(*displacement));
  double (*position)[2] = malloc(g->size * sizeof(*position));
  if (!displacement || !position) {
    free(position);
    free(displacement);
    return nullptr;
  }
  const double width = 1000;
  const double height = 1000;
  const double area = width * height;
  const double k = 0.75 * sqrt(area / g->size);
  const double k_squared = k * k;
  const double inverse_k = 1 / k;
  for (unsigned v = 0; v < g->size; v++) {
    position[v][0] = width / 4 + rand() / ((double)RAND_MAX + 1) * width / 2;
    position[v][1] = height / 4 + rand() / ((double)RAND_MAX + 1) * height / 2;
  }
  double temperature = width / 10;
  const double cooling = temperature / iterations;
  for (unsigned i = 0; i < iterations; i++) {
    for (unsigned v = 0; v < g->size; v++) {
      displacement[v][0] = 0;
      displacement[v][1] = 0;
    }
    for (unsigned u = 1; u < g->size; u++)
      for (unsigned v = 0; v < u; v++) {
        double dx = position[u][0] - position[v][0];
        double dy = position[u][1] - position[v][1];
        if (fabs(dx) < 1e-4 && fabs(dy) < 1e-4) {
          dx = 0.1 * (rand() % 2 ? 1 : -1);
          dy = 0.1 * (rand() % 2 ? 1 : -1);
        }
        const double distance_squared = dx * dx + dy * dy;
        const double repulsion = k_squared / distance_squared;
        displacement[u][0] += dx * repulsion;
        displacement[u][1] += dy * repulsion;
        displacement[v][0] -= dx * repulsion;
        displacement[v][1] -= dy * repulsion;
      }
    for (unsigned u = 0; u < g->size; u++)
      for (const Edge *e = g->edges[u]; e; e = e->next) {
        const unsigned v = e->destination;
        if (u == v || e->destination >= g->size) continue;
        const double dx = position[u][0] - position[v][0];
        const double dy = position[u][1] - position[v][1];
        const double distance = sqrt(dx * dx + dy * dy);
        if (distance < 1e-4) continue;
        const double attraction = distance * inverse_k;
        displacement[u][0] -= dx * attraction;
        displacement[u][1] -= dy * attraction;
      }
    for (unsigned v = 0; v < g->size; v++) {
      const double dx = displacement[v][0];
      const double dy = displacement[v][1];
      const double distance = sqrt(dx * dx + dy * dy);
      if (distance == 0) continue;
      const double capped = distance < temperature ? distance : temperature;
      position[v][0] += dx / distance * capped;
      position[v][1] += dy / distance * capped;
      if (position[v][0] < 0) position[v][0] = 0;
      else if (position[v][0] > width) position[v][0] = width;
      if (position[v][1] < 0) position[v][1] = 0;
      else if (position[v][1] > height) position[v][1] = height;
    }
    temperature -= cooling;
    if (temperature < 0) temperature = 0;
  }
  free(displacement);
  return position;
}



[[nodiscard]] double **create_distance_matrix_by_floyd_warshall(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  const unsigned n = g->size;
  double **distance = malloc(n * sizeof(double *));
  if (!distance) return nullptr;
  for (unsigned u = 0; u < n; u++) {
    distance[u] = malloc(n * sizeof(double));
    if (!distance[u]) {
      for (unsigned v = 0; v < u; v++) free(distance[v]);
      free(distance);
      return nullptr;
    }
  }
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      distance[u][v] = u == v ? 0 : INFINITY;
  for (unsigned v = 0; v < n; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < n && e->weight < distance[v][e->destination])
        distance[v][e->destination] = e->weight;
  for (unsigned w = 0; w < n; w++)
    for (unsigned u = 0; u < n; u++)
      if (distance[u][w] != INFINITY)
        for (unsigned v = 0; v < n; v++)
          if (distance[w][v] != INFINITY && distance[u][w] + distance[w][v] < distance[u][v])
            distance[u][v] = distance[u][w] + distance[w][v];
  for (unsigned w = 0; w < n; w++)
    if (distance[w][w] < 0)
      for (unsigned u = 0; u < n; u++)
        for (unsigned v = 0; v < n; v++)
          if (distance[u][w] != INFINITY && distance[w][v] != INFINITY)
            distance[u][v] = -INFINITY;
  return distance;
}

[[nodiscard]] double **calculateJaccardCoefficientMatrix(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **matrix = malloc(g->size * sizeof(double *));
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++) {
    matrix[u] = malloc(g->size * sizeof(double));
    if (!matrix[u]) {
      for (unsigned v = 0; v < u; v++) free(matrix[v]);
      free(matrix);
      return nullptr;
    }
  }
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        adjacent[v][e->destination] = true;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      unsigned intersection_count = 0, union_count = 0;
      for (unsigned w = 0; w < g->size; w++) {
        if (adjacent[u][w] && adjacent[v][w]) intersection_count++;
        if (adjacent[u][w] || adjacent[v][w]) union_count++;
      }
      if (union_count == 0)
        matrix[u][v] = 1;
      else
        matrix[u][v] = (double)intersection_count / union_count;
    }
  return matrix;
}

[[nodiscard]] double **calculateAdamicAdarIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **scores = malloc(g->size * sizeof(double *));
  if (!scores) return nullptr;
  for (unsigned u = 0; u < g->size; u++) {
    scores[u] = calloc(g->size, sizeof(double));
    if (!scores[u]) {
      for (unsigned v = 0; v < u; v++) free(scores[v]);
      free(scores);
      return nullptr;
    }
  }
  unsigned degrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      degrees[v]++;
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        adjacent[v][e->destination] = true;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        for (unsigned w = 0; w < g->size; w++)
          if (adjacent[u][w] && adjacent[v][w] && degrees[w] > 1)
            scores[u][v] += 1 / log(degrees[w]);
  return scores;
}

[[nodiscard]] double **calculate_preferential_attachment(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **matrix = malloc(g->size * sizeof(double *));
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++) {
    matrix[u] = malloc(g->size * sizeof(double));
    if (!matrix[u]) {
      for (unsigned v = 0; v < u; v++) free(matrix[v]);
      free(matrix);
      return nullptr;
    }
  }
  unsigned degrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      degrees[v]++;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      matrix[u][v] = (double)degrees[u] * degrees[v];
  return matrix;
}

[[nodiscard]] double **calculateOllivierRicciCurvature(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **curvature = malloc(g->size * sizeof(double *));
  if (!curvature) return nullptr;
  for (unsigned u = 0; u < g->size; u++) {
    curvature[u] = calloc(g->size, sizeof(double));
    if (!curvature[u]) {
      for (unsigned v = 0; v < u; v++) free(curvature[v]);
      free(curvature);
      return nullptr;
    }
  }
  double distances[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      distances[u][v] = u == v ? 0 : INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && e->weight < distances[u][e->destination])
        distances[u][e->destination] = e->weight;
  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distances[u][w] + distances[w][v] < distances[u][v])
          distances[u][v] = distances[u][w] + distances[w][v];
  double degrees[g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        degrees[u]++;
  double mu[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    if (degrees[u] > 0) {
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size)
          mu[u][e->destination] = 1 / degrees[u];
    } else {
      mu[u][u] = 1;
    }
  double cost[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        double supply[g->size], demand[g->size];
        for (unsigned i = 0; i < g->size; i++) {
          supply[i] = mu[u][i];
          demand[i] = mu[e->destination][i];
        }
        for (unsigned i = 0; i < g->size; i++)
          for (unsigned j = 0; j < g->size && supply[i] > 0; j++)
            if (demand[j] > 0) {
              double gain = supply[i] < demand[j] ? supply[i] : demand[j];
              cost[u][e->destination] += gain * distances[i][j];
              supply[i] -= gain;
              demand[j] -= gain;
            }
      }
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && distances[u][e->destination] > 0 && !isinf(distances[u][e->destination]))
        curvature[u][e->destination] = 1 - cost[u][e->destination] / distances[u][e->destination];
  return curvature;
}

[[nodiscard]] double **calculate_forman_ricci_curvature(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **curvature = allocate_zero_matrix(g->size, g->size);
  if (!curvature) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e1 = g->edges[v]; e1; e1 = e1->next)
      if (e1->destination < g->size && e1->weight > 0) {
        curvature[v][e1->destination] = 2;
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next)
          if (e2->destination < g->size && e2->weight > 0 && e2->destination != e1->destination)
            curvature[v][e1->destination] -= sqrt(e2->weight / e1->weight);
        for (Edge *e2 = g->edges[e1->destination]; e2; e2 = e2->next)
          if (e2->destination < g->size && e2->weight > 0 && e2->destination != v)
            curvature[v][e1->destination] -= sqrt(e2->weight / e1->weight);
      }
  return curvature;
}

[[nodiscard]] double **calculate_resource_allocation_index(const Graph *g) {
  if (!g) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !has_directed_edge(g, u, v))
        for (unsigned w = 0; w < g->size; w++)
          if (has_directed_edge(g, u, w) && has_directed_edge(g, w, v) && get_out_degree(g, w) > 0)
            matrix[u][v] += 1 / (double)get_out_degree(g, w);
  return matrix;
}

[[nodiscard]] double **create_directed_normalized_laplacian_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **laplacian = allocate_zero_matrix(g->size, g->size);
  if (!laplacian) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      laplacian[v][v] = 1;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size)
          laplacian[v][e->destination] -= e->weight / sum_out_weights(g, v);
  return laplacian;
}

[[nodiscard]] double **create_undirected_normalized_laplacian_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **laplacian = allocate_zero_matrix(g->size, g->size);
  if (!laplacian) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      laplacian[v][v] = 1;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && sum_out_weights(g, e->destination) > 0)
          laplacian[v][e->destination] -= e->weight / sqrt(sum_out_weights(g, v) * sum_out_weights(g, e->destination));
  return laplacian;
}

[[nodiscard]] double **create_seidel_adjacency_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      matrix[u][v] = u == v ? 0 : -1;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size)
        matrix[u][e->destination] = 1;
  return matrix;
}

[[nodiscard]] double **calculate_cosine_similarity_matrix(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **sim = allocate_zero_matrix(g->size, g->size);
  if (!sim) return nullptr;
  double profiles[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        profiles[v][e->destination] += e->weight;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      double dot = 0;
      double norm_u = 0;
      double norm_v = 0;
      for (unsigned w = 0; w < g->size; w++) {
        dot += profiles[u][w] * profiles[v][w];
        norm_u += profiles[u][w] * profiles[u][w];
        norm_v += profiles[v][w] * profiles[v][w];
      }
      double denom = sqrt(norm_u) * sqrt(norm_v);
      sim[u][v] = denom == 0 ? 0 : dot / denom;
    }
  return sim;
}

static void solve(unsigned n, double A[n][n], double b[n], double x[n]) {
  for (unsigned i = 0; i < n; i++)
    for (unsigned r = i + 1; r < n; r++) {
      double f = A[r][i] / A[i][i];
      for (unsigned c = i; c < n; c++) A[r][c] -= f * A[i][c];
      b[r] -= f * b[i];
    }
  for (int i = (int)n - 1; i >= 0; i--) {
    double sum = b[i];
    for (unsigned c = i + 1; c < n; c++) sum -= A[i][c] * x[c];
    x[i] = sum / A[i][i];
  }
}

[[nodiscard]] double **calculate_lewis_weights(const Graph *g) {
  if (!g) return nullptr;
  unsigned n = g->size;
  if (n > 0 && !g->edges) return nullptr;
  double **w = malloc(n * sizeof(double *));
  for (unsigned u = 0; u < n; u++) {
    w[u] = calloc(n, sizeof(double));
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        w[u][e->destination] = 1;
  }
  for (unsigned iter = 0; iter < 100; iter++) {
    double L[n][n] = {};
    for (unsigned u = 0; u < n; u++) L[u][u] = 1e-12;
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next) {
        unsigned v = e->destination;
        if (u < v && e->weight > 0) {
          double c = (e->weight * e->weight) / w[u][v];
          L[u][u] += c;
          L[v][v] += c;
          L[u][v] -= c;
          L[v][u] -= c;
        }
      }
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next) {
        unsigned v = e->destination;
        if (u < v && e->weight > 0) {
          double A[n][n], b[n] = {}, x[n] = {};
          for (unsigned r = 0; r < n; r++)
            for (unsigned c = 0; c < n; c++)
              A[r][c] = L[r][c];
          b[u] = 1;
          b[v] = -1;
          solve(n, A, b, x);
          double r_eff = fmax(0.0, x[u] - x[v]);
          w[u][v] = w[v][u] = e->weight * sqrt(r_eff);
        }
      }
    }
  return w;
}




[[nodiscard]] double complex *calculate_adjacency_spectrum(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned n = g->size;
  double complex *eigenvalues = calloc(n, sizeof(double complex));
  if (!eigenvalues) return nullptr;
  double complex A[n][n] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        A[u][e->destination] += e->weight;
  unsigned m = n;
  unsigned iter = 0;
  const double eps = 1e-12;
  while (m > 0) {
    if (m == 1) {
      eigenvalues[0] = A[0][0];
      break;
    }
    double row_norm = 0;
    for (unsigned j = 0; j < m - 1; j++) row_norm += cabs(A[m - 1][j]);
    double tol = eps * (cabs(A[m - 2][m - 2]) + cabs(A[m - 1][m - 1]));
    if (row_norm <= (tol > 0 ? tol : eps)) {
      eigenvalues[m - 1] = A[m - 1][m - 1];
      m--;
      iter = 0;
      continue;
    }
    double complex shift;
    if (iter > 0 && iter % 10 == 0) {
      shift = cabs(A[m - 1][m - 2]) + 0.5 * I;
    } else {
      double complex a = A[m - 2][m - 2];
      double complex b = A[m - 2][m - 1];
      double complex c = A[m - 1][m - 2];
      double complex d = A[m - 1][m - 1];
      double complex trace = a + d;
      double complex s = csqrt(trace * trace - 4 * (a * d - b * c));
      double complex r1 = 0.5 * (trace + s);
      double complex r2 = 0.5 * (trace - s);
      shift = (cabs(r1 - d) < cabs(r2 - d)) ? r1 : r2;
    }
    qr_step(m, n, A, shift);
    iter++;
  }
  return eigenvalues;
}

[[nodiscard]] double complex *calculate_ihara_zeta_function_poles(const Graph *g, unsigned *count) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned m = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      m++;
  if (m == 0) {
    *count = 0;
    return nullptr;
  }
  double W[m][m] = {};
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e1 = g->edges[u]; e1; e1 = e1->next) {
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next) {
          if (e1->destination == v)
            if (e2->destination != u || (get_weighted_edge_occurrence(g, u, e1) ^ (u == v)) != get_weighted_edge_occurrence(g, v, e2))
              W[i][j] = 1;
          j++;
        }
      i++;
    }
  double complex c[m + 1] = {};
  c[m] = 1;
  double B[m][m];
  for (unsigned i = 0; i < m; i++)
    for (unsigned j = 0; j < m; j++)
      B[i][j] = i == j ? 1 : 0;
  for (unsigned step = 1; step <= m; step++) {
    double A[m][m] = {};
    for (unsigned i = 0; i < m; i++)
      for (unsigned j = 0; j < m; j++)
        for (unsigned k = 0; k < m; k++)
          A[i][j] += W[i][k] * B[k][j];
    double trace = 0;
    for (unsigned i = 0; i < m; i++) trace += A[i][i];
    c[m - step] = -trace / step;
    for (unsigned i = 0; i < m; i++)
      for (unsigned j = 0; j < m; j++)
        B[i][j] = A[i][j] + (i == j ? creal(c[m - step]) : 0);
  }
  double complex roots[m];
  for (unsigned i = 0; i < m; i++) roots[i] = cpow(0.4 + 0.9 * I, i);
  for (int iter = 0; iter < 2000; iter++)
    for (unsigned i = 0; i < m; i++) {
      double complex num = 0;
      for (int k = (int)m; k >= 0; k--) num = num * roots[i] + c[k];
      double complex denom = 1;
      for (unsigned j = 0; j < m; j++)
        if (i != j)
          denom *= roots[i] - roots[j];
      roots[i] -= num / denom;
    }
  unsigned pole_count = 0;
  for (unsigned i = 0; i < m; i++)
    if (cabs(roots[i]) > 1e-5)
      pole_count++;
  double complex *poles = malloc(pole_count * sizeof(double complex));
  unsigned p_idx = 0;
  for (unsigned i = 0; i < m; i++)
    if (cabs(roots[i]) > 1e-5)
      poles[p_idx++] = 1 / roots[i];
  *count = pole_count;
  return poles;
}



int main() {
  return 0;
}
