//! Partitioned append-only event log.
//!
//! Shared core: nothing here may depend on baseball-specific code.
//!
//! Records are routed to a partition by key (for example a game id), so every record for one key is
//! read back in the order it was appended. Consumers track their position as an [`Offset`] per partition.

/// Position of a record within one partition. Offsets start at 0 and increase by one per record.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub struct Offset(pub u64);

/// Index of a partition, in `0..partition_count`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub struct Partition(pub u32);

/// Picks the partition for a key.
///
/// The hash must be the same on every run, platform and Rust release, because a replay has to land each
/// key on the same partition every time. The standard library's `DefaultHasher` doesn't promise that
/// (its algorithm may change between releases), so this uses 64-bit FNV-1a, which is fixed and simple.
///
/// # Panics
///
/// Panics if `partition_count` is zero.
#[must_use]
pub fn partition_for(key: &str, partition_count: u32) -> Partition {
    assert!(partition_count > 0, "a log needs at least one partition");
    let index = fnv1a_64(key.as_bytes()) % u64::from(partition_count);
    Partition(u32::try_from(index).expect("index is below partition_count, which fits in u32"))
}

/// 64-bit FNV-1a hash.
fn fnv1a_64(bytes: &[u8]) -> u64 {
    const OFFSET_BASIS: u64 = 0xcbf2_9ce4_8422_2325;
    const PRIME: u64 = 0x0000_0100_0000_01b3;
    bytes
        .iter()
        .fold(OFFSET_BASIS, |hash, &b| (hash ^ u64::from(b)).wrapping_mul(PRIME))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn same_key_always_maps_to_same_partition() {
        let first = partition_for("game-2025-04-01-A", 3);
        for _ in 0..100 {
            assert_eq!(partition_for("game-2025-04-01-A", 3), first);
        }
    }

    #[test]
    fn fnv1a_matches_published_test_vectors() {
        assert_eq!(fnv1a_64(b""), 0xcbf2_9ce4_8422_2325);
        assert_eq!(fnv1a_64(b"a"), 0xaf63_dc4c_8601_ec8c);
        assert_eq!(fnv1a_64(b"foobar"), 0x8594_4171_f739_67e8);
    }

    #[test]
    fn partitions_are_in_range() {
        for i in 0..1000 {
            let p = partition_for(&format!("game-{i}"), 3);
            assert!(p.0 < 3);
        }
    }

    #[test]
    fn keys_spread_over_partitions() {
        let mut counts = [0u32; 3];
        for i in 0..3000 {
            counts[partition_for(&format!("game-{i}"), 3).0 as usize] += 1;
        }
        assert!(counts.iter().all(|&c| c > 800), "uneven spread: {counts:?}");
    }
}
