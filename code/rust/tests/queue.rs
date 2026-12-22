use algods::ds::queue::Queue;

/* The defining property of a queue: first in, first out. */
#[test]
fn fifo_order() {
    let mut q = Queue::new();

    // region usage
    /* Enqueue 1, 2, 3 in order. The front of the queue is the 1 enqueued first. */
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    /* front returns Option<&T>, hence Some(&1) in the assertion — note the reference. */
    assert_eq!(q.front(), Some(&1));

    /* dequeue returns Option<T>. Some(1) means "got a 1"; None means "the queue was empty". */
    assert_eq!(q.dequeue(), Some(1));
    assert_eq!(q.dequeue(), Some(2));
    assert_eq!(q.dequeue(), Some(3));
    // endregion usage

    assert!(q.is_empty());
    assert_eq!(q.len(), 0);
}

#[test]
fn dequeue_on_empty_returns_none() {
    /* An empty queue does not panic, it returns None — failure is encoded in the type. */
    let mut q: Queue<i32> = Queue::new();
    assert_eq!(q.dequeue(), None);
    assert_eq!(q.front(), None);
}

#[test]
fn front_does_not_remove() {
    let mut q = Queue::new();
    q.enqueue(7);
    assert_eq!(q.front(), Some(&7));
    assert_eq!(q.len(), 1); /* the element is still there */
    assert_eq!(q.dequeue(), Some(7)); /* only now is it really taken out */
}

#[test]
fn wraps_around() {
    /* head must wrap past the end of the buffer and reuse the slots freed earlier. */
    let mut q = Queue::new();

    /* The buffer starts with 8 slots. Enqueueing 5 and dequeueing 5 moves head to index 5
     * while leaving every slot behind it free. */
    for value in 0..5 {
        q.enqueue(value);
    }
    for expected in 0..5 {
        assert_eq!(q.dequeue(), Some(expected));
    }
    assert!(q.is_empty());

    /* The next 5 enqueues write at indices 5, 6, 7 and then wrap to 0, 1. A wrong modulo
     * would walk off the end of the buffer or overwrite elements that are still live. */
    for value in 100..105 {
        q.enqueue(value);
    }
    assert_eq!(q.len(), 5);
    for expected in 100..105 {
        assert_eq!(q.dequeue(), Some(expected));
    }
    assert!(q.is_empty());
}

#[test]
fn grows_when_full() {
    /* Filling the queue forces the buffer to double, and the order must survive the unrolling. */
    let mut q = Queue::new();

    /* Shift head away from index 0 first, so growth has to unroll a wrapped buffer rather
     * than the trivial case where everything already starts at index 0. */
    q.enqueue(-1);
    q.enqueue(-2);
    assert_eq!(q.dequeue(), Some(-1));
    assert_eq!(q.dequeue(), Some(-2));

    /* 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so at least four grows happen. */
    for value in 0..100 {
        q.enqueue(value);
    }
    assert_eq!(q.len(), 100);

    /* First in, first out: the dequeue order has to be 0, 1, ..., 99. */
    for expected in 0..100 {
        assert_eq!(q.dequeue(), Some(expected));
    }
    assert!(q.is_empty());
}

#[test]
fn works_for_any_type() {
    /* Generics: the same code can store Strings. as_deref() turns Option<String> into Option<&str>. */
    let mut q = Queue::new();
    q.enqueue(String::from("a"));
    q.enqueue(String::from("b"));
    assert_eq!(q.front().map(String::as_str), Some("a"));
    assert_eq!(q.dequeue().as_deref(), Some("a"));
    assert_eq!(q.len(), 1);
}
